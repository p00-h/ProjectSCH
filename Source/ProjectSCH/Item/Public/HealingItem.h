#pragma once

#include "CoreMinimal.h"
#include "PotionItem.h"
#include "HealingItem.generated.h"


UCLASS()
class PROJECTSCH_API AHealingItem : public APotionItem
{
	GENERATED_BODY()

public:
	AHealingItem(); 

	virtual void ActivateItem(AActor* Activator) override;
};
