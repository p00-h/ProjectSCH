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

void UInventoryComponent::AddItem(const FName& item)
{
	/*ABaseItem* item = Cast<ABaseItem>(Item);*/
	
	if (int32& Val = Inventory.FindOrAdd(item))
	{
		Val++;
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Blue, FString::Printf(TEXT("Same ItemType:%s , ItemCount:%d"), *item.ToString(), Val));
	}
	else
	{
		Val++;
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Blue, FString::Printf(TEXT("New ItemType:%s , ItemCount:%d"), *item.ToString(), Val));
	}

	for (const auto& it : Inventory)
	{
		UE_LOG(LogTemp, Warning, TEXT("ItemType:%s , ItemCount:%d"), *it.Key.ToString(), it.Value);
	}
}

TMap<FName, int32> UInventoryComponent::GetSnapshot() const
{
	return Inventory; 
}
