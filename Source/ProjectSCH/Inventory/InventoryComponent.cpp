#include "Inventory/InventoryComponent.h"
#include "Item/Public/BaseItem.h"
#include "Controller/SCHPlayerController.h"
#include "Character/SCHCharacter.h"
#include "Blueprint/UserWidget.h"

UInventoryComponent::UInventoryComponent()
{
PrimaryComponentTick.bCanEverTick = false;
}

void UInventoryComponent::BeginPlay()
{
	Super::BeginPlay();
	//인벤토리 크기를 설정 
	Items.SetNum(InventorySize);
	//인벤토리 위젯 존재여부 
	if (InventoryWidgetClass)
	{
		ASCHPlayerController* PlayerController = Cast<ASCHPlayerController>(GetOwner()->GetInstigatorController());
		if (PlayerController)
		{
			InventoryWidget = CreateWidget<UUserWidget>(PlayerController, InventoryWidgetClass);
		}
	}
}
void UInventoryComponent::AddItem(FName ItemID)
{
	if (ItemID == NAME_None)
	{
		return; 
	}
	for (int32 i=0; i<Items.Num(); i++)
	{
		if (Items[i].ItemID == NAME_None)
		{
			Items[i].ItemID = ItemID;
		}
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Add Item Slot[%d], ItemID:%s" ), i, *ItemID.ToString()));
		}
		if (Items.Num() >= InventorySize)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Full Item Slot")));

			return;
		}
	}
}

//void UInventoryComponent::AddItem(const FName& item)
//{
//	/*ABaseItem* item = Cast<ABaseItem>(Item);*/
//	
//	if (int32& Val = Inventory.FindOrAdd(item))
//	{
//		Val++;
//		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Blue, FString::Printf(TEXT("Same ItemType:%s , ItemCount:%d"), *item.ToString(), Val));
//	}
//	else
//	{
//		Val++;
//		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Blue, FString::Printf(TEXT("New ItemType:%s , ItemCount:%d"), *item.ToString(), Val));
//	}
//
//	for (const auto& it : Inventory)
//	{
//		UE_LOG(LogTemp, Warning, TEXT("ItemType:%s , ItemCount:%d"), *it.Key.ToString(), it.Value);
//	}
//}

void UInventoryComponent::UseItem(int32 SlotIndex)
{
	// 특정 슬롯에 아이템이 있는지 확인 
	if (!Items.IsValidIndex(SlotIndex))
	{
		return;
	}

	FName const ItemIDToUse = Items[SlotIndex].ItemID;
	if (ItemIDToUse == NAME_None)
	{
		return;
	}

	if (ItemIDToUse == "HealingPotion")
	{
		ASCHCharacter* Player = Cast<ASCHCharacter>(GetOwner());
		ABaseItem* Item = Cast<ABaseItem>(GetOwner());
		if (Player)
		{
			//체력 회복 가져오기 

			// 아이템을 소모했으니 빈칸으로 만들어줍니다.
			Items[SlotIndex].ItemID = NAME_None;
		}
	}
	else if (ItemIDToUse == "Pistol") // 아이템이 총이면
	{
		ACharacter* Player = Cast<ACharacter>(GetOwner());
		if (Player)
		{
			if (GEngine)
			{
				// 총을 장착했다고 메세지 뛰웁니다.
				GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Blue, TEXT("총 장착!"));
			}

			// 해당 아이템 슬롯을 빈 슬롯으로 만듭니다.
			Items[SlotIndex].ItemID = NAME_None;
		}
	}
	else if (ItemIDToUse == "StaminaPotion") // 아이템이 사과면
	{
		if (GEngine)
		{
			// AddOnScreenDebugMessage함수를 이용해서 사용할 수 없는 아이템이라고 출력
			GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Yellow, TEXT("사용할 수 없는 아이템입니다."));
		}
	}
}

TMap<FName, int32> UInventoryComponent::GetSnapshot() const
{
	return Inventory; 
}
