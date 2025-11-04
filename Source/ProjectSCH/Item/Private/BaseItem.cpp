#include "Item/Public/BaseItem.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "Character/SCHCharacter.h"
#include "LineTrace/ItemeTraceComponent.h"
#include "Inventory/InventoryComponent.h"

ABaseItem::ABaseItem()
{
	PrimaryActorTick.bCanEverTick = false;

	ItemType = "DefaultItem"; 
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

	Collision->OnComponentBeginOverlap.AddDynamic(this, &ABaseItem::OnItemOverlap);
	Collision->OnComponentEndOverlap.AddDynamic(this, &ABaseItem::OnItemEndOverlap);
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
}

void ABaseItem::ActivateItem(AActor* Activator) {}

FName ABaseItem::GetItemType() const
{
	return ItemType;
}
void ABaseItem::DestroyItem()
{
	Destroy(); 
}

void ABaseItem::OnPickup(ASCHCharacter* Picker)
{
	//AActor  
	AActor* HitActor = Picker->ItemeTraceComponent->PerformLineTrace(false);
	ABaseItem* Item = Cast<ABaseItem>(HitActor);
	/*UInventoryComponent* Inv = Cast<UInventoryComponent>(Picker->FindComponentByClass<UInventoryComponent>());*/

	/*if (!Inv || !Item) return;*/
	//ItemCount++; //BaseItem ItemCount = 0 -> ItemCount++ -> 1 -> inv->AddItem(..ItemCount) -> Destroy() -> ItemCount = 0 -> ItemCount++ -> 1 -> Inv->AddItem(..ItemCount)
	/*Inv->AddItem(Item, ItemCount);*/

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
			MeshComp->CustomDepthStencilValue = 253; 
		}
		MeshComp->MarkRenderStateDirty();
	}
}