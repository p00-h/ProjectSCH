#include "Item/Public/StaminaItem.h"
#include "Character/SCHCharacter.h"

AStaminaItem::AStaminaItem()
{
	ItemType = "StaminaItem";
	Amount = 25.0f;
}

void AStaminaItem::ActivateItem(AActor* Activator)
{
	ASCHCharacter* Character = Cast<ASCHCharacter>(Activator);

	if (Character && Character->ActorHasTag("Player"))
	{
		Character->AddStamina(Amount);
	}
}