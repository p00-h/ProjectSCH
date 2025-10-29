#include "Item/Public/BaseItem.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "Character/SCHCharacter.h"
#include "Item/Public/Inventory.h"

ABaseItem::ABaseItem()
{
	PrimaryActorTick.bCanEverTick = false;

	ItemType = "DefaultItem"; 
	ItemCount = 0;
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
	//인벤토리 저장 - 추후 개발
	AInventory* inv = Cast<AInventory>(GetOwner());
	ItemCount++;
	//inv->AddItem()
	//월드에서 Destroy() 
	DestroyItem();
}


