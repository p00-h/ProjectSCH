#include "Item/Public/BaseItem.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "Character/SCHCharacter.h"
#include "Controller/SCHPlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "LineTrace/ItemeTraceComponent.h"
#include "Components/WidgetComponent.h"

ABaseItem::ABaseItem()
{
	PrimaryActorTick.bCanEverTick = true;

	ItemID = "DefaultItem";
	ItemCollisionRadius = 100.0f;

	Scene = CreateDefaultSubobject<USceneComponent>(TEXT("Scene"));
	SetRootComponent(Scene);
	
	Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	Collision->SetupAttachment(Scene);
	Collision->SetCollisionProfileName(TEXT("Item"));
	Collision->SetGenerateOverlapEvents(true);
	Collision->SetSphereRadius(ItemCollisionRadius);

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetupAttachment(Collision);

	InteractWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("InteractWidget"));
	InteractWidget->SetupAttachment(Scene);
	InteractWidget->SetWidgetSpace(EWidgetSpace::World);
	InteractWidget->SetDrawAtDesiredSize(true);          
	InteractWidget->SetTwoSided(true);
	InteractWidget->SetRelativeLocation(FVector(0, 0, 200));
	InteractWidget->SetHiddenInGame(true);
	InteractWidget->SetVisibility(false);
	InteractWidget->SetTranslucentSortPriority(20); 

	Collision->OnComponentBeginOverlap.AddDynamic(this, &ABaseItem::OnItemOverlap);
	Collision->OnComponentEndOverlap.AddDynamic(this, &ABaseItem::OnItemEndOverlap);
}
void ABaseItem::BeginPlay()
{
	Super::BeginPlay();

	if (InteractWidget)
	{
		if (InteractWidget->GetWidget() == nullptr)
		{
			if (InteractWidgetClass)
			{
				InteractWidget->SetWidgetClass(InteractWidgetClass);
				InteractWidget->InitWidget(); // 인스턴스 생성
			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("InteractWidgetClass is not set on %s"), *GetName());
			}
		}
		InteractWidget->SetHiddenInGame(true);
		InteractWidget->SetVisibility(false);
	}
}
void ABaseItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 위젯이 숨겨져 있으면 계산 안함
	if (!InteractWidget || InteractWidget->bHiddenInGame) return;

	// 플레이어 카메라 가져오기
	if (APlayerCameraManager* Cam = UGameplayStatics::GetPlayerCameraManager(this, 0))
	{
		// 카메라 위치와 위젯 위치
		FVector CamLocation = Cam->GetCameraLocation();
		FVector WidgetLocation = InteractWidget->GetComponentLocation();

		// 카메라를 바라보는 방향 벡터
		FVector DirectionToCamera = (CamLocation - WidgetLocation).GetSafeNormal();

		// LookAt 회전 계산 (Yaw만 사용하면 더 자연스러움)
		FRotator LookAtRotation = DirectionToCamera.Rotation();

		// 또는 Yaw만 회전시키려면:
		// FRotator LookAtRotation = FRotator(0.f, DirectionToCamera.Rotation().Yaw, 0.f);

		InteractWidget->SetWorldRotation(LookAtRotation);
	}
}
void ABaseItem::OnItemOverlap(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	UE_LOG(LogTemp, Warning, TEXT("Overlap"));
	if (OtherActor && OtherActor->ActorHasTag("Player"))
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, FString::Printf(TEXT("Overlap!!!")));
		ActivateItem(OtherActor);

		if (ASCHCharacter* Player = Cast<ASCHCharacter>(OtherActor))
		{
			Player->NearByItem = this;
			ShowUI(true);
		}
	}
}

void ABaseItem::OnItemEndOverlap(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex)
{
	if (ASCHCharacter* Player = Cast<ASCHCharacter>(OtherActor))
	{
		if (Player->NearByItem == this) {
			Player->NearByItem = nullptr; 
		}
	}
	ShowUI(false);
	SetOutLine(false);
}

void ABaseItem::ActivateItem(AActor* Activator) {}

FName ABaseItem::GetItemID() const
{
	return ItemID;
}
void ABaseItem::DestroyItem()
{
	Destroy(); 
}

void ABaseItem::OnPickup(ASCHCharacter* Picker)
{
	if (auto* PC = Cast<ASCHPlayerController>(UGameplayStatics::GetPlayerController(this,0)))
	{
		PC->AddItemMessage(FText::FromString(TEXT("HealingItem +1")));
	}
	DestroyItem();
}

void ABaseItem::SetOutLine(bool bEnable)
{
	if (!IsValid(this)) return; 

	TArray<UMeshComponent*> MeshComps; 
	GetComponents<UMeshComponent>(MeshComps);

	for (UMeshComponent* MeshComp : MeshComps)
	{
		if (MeshComp)
		{
			MeshComp->SetRenderCustomDepth(bEnable);
			MeshComp->SetCustomDepthStencilWriteMask(ERendererStencilMask::ERSM_Default);
			MeshComp->SetCustomDepthStencilValue(bEnable ? true : false);
			MeshComp->MarkRenderStateDirty();
		}
	}
}
void ABaseItem::ShowUI(bool bShow)
{
	if (!InteractWidget) return;
	InteractWidget->SetHiddenInGame(!bShow);
	InteractWidget->SetVisibility(bShow);
	SetActorTickEnabled(bShow);
}