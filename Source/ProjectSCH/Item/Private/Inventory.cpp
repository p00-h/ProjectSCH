#include "Item/Public/Inventory.h"
#include "Item/Public/BaseItem.h"

AInventory::AInventory()
{
	PrimaryActorTick.bCanEverTick = false;	
}

void AInventory::BeginPlay()
{
	Super::BeginPlay();
	
}

void AInventory::AddItem(ABaseItem* item)
{
	if (item)
	{
		Items.Add(item);
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, FString::Printf(TEXT("Inventory Add Item: %s"), *item->GetName()));
	}
}
