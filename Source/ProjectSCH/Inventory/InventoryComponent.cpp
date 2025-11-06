#include "Inventory/InventoryComponent.h"
#include "Item/Public/PotionItem.h"
#include "Controller/SCHPlayerController.h"
#include "Character/SCHCharacter.h"
#include "Blueprint/UserWidget.h"
#include "LineTrace/ItemeTraceComponent.h"
#include "Components/SpotLightComponent.h"
#include "Kismet/GameplayStatics.h"
#include "ItemData/ItemData.h"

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

	for (int32 i = 0; i < Items.Num(); i++)
	{
		if (Items[i].ItemID == NAME_None)
		{
			Items[i].ItemID = ItemID;
			Items[i].ItemCount++;
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Add Item Slot[%d], ItemID:%s"), i, *ItemID.ToString()));
			return;
		}
		if (Items[i].ItemID == ItemID)
		{
			Items[i].ItemCount++;
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Add Slot[%d], ItemID:%s , ItemCount:%d"), 
				i, *ItemID.ToString(), Items[i].ItemCount));
			return; 
		}
	}
	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Full Item")));
}

void UInventoryComponent::UseItem(int32 SlotIndex)
{
	//사용할 아이템이 있는 특정 슬롯이 유효한지 체크 
	if (!Items.IsValidIndex(SlotIndex))
	{
		return;
	}

	//사용할 아이템이 있는 특정 슬롯에 아이템이 유효한지 체크 
	FName const ItemIDToUse = Items[SlotIndex].ItemID;
	if (ItemIDToUse == NAME_None)
	{
		return;
	}

	if (ItemIDToUse == FName("HealingPotion"))
	{
		ASCHCharacter* Player = Cast<ASCHCharacter>(GetOwner());
		ABaseItem* Item = Cast<ABaseItem>(GetOwner());

		if (Player)
		{
			float heal = 30.0f; 
			Player->AddHealth(heal);
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Current Health: %f"),heal,Player->GetHealth()));
			if (Items[SlotIndex].ItemCount > 1)
			{
				Items[SlotIndex].ItemCount--;
			}
			else
			{
				Items[SlotIndex].ItemID = NAME_None;
			}
			OnInventoryUpdated.Broadcast();
		}
		else
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("No Healing Item")));
		}
	}
	else if (ItemIDToUse == FName("Pistol")) 
	{
		ASCHCharacter* Player = Cast<ASCHCharacter>(GetOwner());

		if (Player)
		{
			if (Player->SkeletalComp)
			{
				//EquipWeapon Mesh ��Ÿ��  
				Player->SkeletalComp->SetOnlyOwnerSee(true);
				Player->SkeletalComp->SetVisibility(true, true);
			}
			if (Player->EquipWeaponMesh)
			{
				Player->EquipWeaponMesh->SetVisibility(true);
				Player->PistolLightMesh->SetVisibility(true);
				Player->HandLight->SetVisibility(true);
				Player->MAG->SetVisibility(true);
				Player->MAG_C->SetVisibility(true);
				Player->HandLight->SetVisibility(true);
				Player->FireFlash->SetVisibility(false);
			}
			UAnimInstance* AnimInstance = Player->EquipWeaponMesh->GetAnimInstance();
			UAnimInstance* PickUpWeapon = Player->SkeletalComp->GetAnimInstance();

			if (PickUpWeapon && P_RaiseMontage)
			{
				// 무기 픽업 몽타주 재생
				PickUpWeapon->Montage_Play(P_RaiseMontage);
				PickUpWeapon->Montage_Play(G_RaiseMontage);
				UE_LOG(LogTemp, Warning, TEXT("총 주워썽!"));
			}

			else
			{
				UE_LOG(LogTemp, Warning, TEXT("힣.. 총이 안보인다"));
			}
			if (Player->EquipSFX && Player->EquipWeaponMesh)
			{
				UGameplayStatics::SpawnSoundAttached(
					Player->EquipSFX,
					Player->EquipWeaponMesh,     // 총 메시에 붙여서 재생
					NAME_None, FVector::ZeroVector,
					EAttachLocation::KeepRelativeOffset,
					true                          // bStopWhenAttachedToDestroyed
				);
			}
			if (Player->ReloadSFX && Player->EquipWeaponMesh)
			{
				UGameplayStatics::SpawnSoundAttached(
					Player->ReloadSFX,
					Player->EquipWeaponMesh
				);
			}
			if (Items[SlotIndex].ItemCount > 1)
			{
				Items[SlotIndex].ItemCount--;
			}
			else
			{
				Items[SlotIndex].ItemID = NAME_None;
			}
			OnInventoryUpdated.Broadcast();
		}
	}
	else if (ItemIDToUse == FName("StaminaPotion")) // 아이템이 사과면
	{
		ASCHCharacter* Player = Cast<ASCHCharacter>(GetOwner());
		
		if (Player)
		{
			//스테미나 회복 가져오기 
			float energy = 20.0f;
			Player->AddStamina(energy);
			//아이템을 소모 -> 빈칸으로 만들어준다.
			if (Items[SlotIndex].ItemCount > 1)
			{
				Items[SlotIndex].ItemCount--;
			}
			else
			{
				Items[SlotIndex].ItemID = NAME_None;
			}
			OnInventoryUpdated.Broadcast();
		}
	}
}

TArray<FInventorySlot> UInventoryComponent::GetSnapshot() const
{
	return Items; 
}
FInventorySlot UInventoryComponent::GetSlot(int32 Index) const
{
	return Items.IsValidIndex(Index) ? Items[Index] : FInventorySlot{};
}

bool UInventoryComponent::RemoveItem(FName ItemID)
{
	if (ItemID == NAME_None)
		return false;

	for (FInventorySlot& Slot : Items)
	{
		if (Slot.ItemID == ItemID)
		{
			if (Slot.ItemCount > 1)
			{
				Slot.ItemCount--;
			}
			else
			{
				Slot.ItemID = NAME_None;
				Slot.ItemCount = 0;
			}

			OnInventoryUpdated.Broadcast();
			GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Yellow,
				FString::Printf(TEXT("Removed Item: %s"), *ItemID.ToString()));
			return true;
		}
	}
	return false;
}
