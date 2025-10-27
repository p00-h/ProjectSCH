#pragma once

#include "CoreMinimal.h"
#include "PotionItem.h"
#include "StaminaItem.generated.h"

UCLASS()
class PROJECTSCH_API AStaminaItem : public APotionItem
{
	GENERATED_BODY()
	
public:
	AStaminaItem(); 

	virtual void ActivateItem(AActor* Activator) override;
};
