#pragma once

#include "CoreMinimal.h"
#include "BaseItem.h"
#include "PotionItem.generated.h"

UCLASS()
class PROJECTSCH_API APotionItem : public ABaseItem
{
	GENERATED_BODY()

public:
	APotionItem(); 

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Item/Potion")
	float Amount; 
	virtual float GetUseAmount_Implementation() const { return Amount; }
};
