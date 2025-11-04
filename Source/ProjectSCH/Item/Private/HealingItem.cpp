#include "Item/Public/HealingItem.h"
#include "Character/SCHCharacter.h"

AHealingItem::AHealingItem()
{
	ItemID = "HealingPotion";
	Amount = 30.0f; 
}

void AHealingItem::ActivateItem(AActor* Activator)
{
	ASCHCharacter* Character = Cast<ASCHCharacter>(Activator);
}