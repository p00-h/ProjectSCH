#include "Inventory/InventoryComponent.h"
#include "Item/Public/BaseItem.h"

UInventoryComponent::UInventoryComponent()
{
PrimaryComponentTick.bCanEverTick = false;
}

void UInventoryComponent::BeginPlay()
{
Super::BeginPlay();
}

void UInventoryComponent::AddItem(FName item, int32& itemcount)
{
	/*ABaseItem* item = Cast<ABaseItem>(Item);*/
	
	//if (item)
	//{
	//	Inventory.Add(Item->GetItemType(), itemcount);//Key: FString , Value: int32 
	//}
	
	for (const auto& it : Inventory)
	{
		/*if (it.Key != item->GetItemType())
		{
			Inventory.Add(item->GetItemType(), itemcount);
		}
		
		if (it.Key == item->GetItemType())
		{
			GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Blue, FString::Printf(TEXT("ItemName: %s, ItemCount: %d"), *it.Key.ToString(), it.Value));
		}*/
	}
}
