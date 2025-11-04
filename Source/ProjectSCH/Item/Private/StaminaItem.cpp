#include "Item/Public/StaminaItem.h"
#include "Character/SCHCharacter.h"

AStaminaItem::AStaminaItem()
{
	ItemID = "StaminaPotion";
	Amount = 25.0f;
}

void AStaminaItem::ActivateItem(AActor* Activator)
{
	ASCHCharacter* Character = Cast<ASCHCharacter>(Activator);
}