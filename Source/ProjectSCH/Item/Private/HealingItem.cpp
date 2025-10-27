#include "Item/Public/HealingItem.h"
#include "Character/SCHCharacter.h"

AHealingItem::AHealingItem()
{
	ItemType = "HealingItem"; 
	Amount = 30.0f; 
}

void AHealingItem::ActivateItem(AActor* Activator)
{
	ASCHCharacter* Character = Cast<ASCHCharacter>(Activator);
	
	if (Character && Character->ActorHasTag("Player"))
	{
		Character->AddHealth(Amount);
	}
}