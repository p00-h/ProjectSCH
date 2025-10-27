#include "Item/Public/Inventory.h"
#include "Item/Public/BaseItem.h"

AInventory::AInventory()
{
	PrimaryActorTick.bCanEverTick = true;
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
	}
}
