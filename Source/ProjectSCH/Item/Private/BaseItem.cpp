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
	PrimaryActorTick.bCanEverTick = false;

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
}