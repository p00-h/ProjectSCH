#pragma once

#include "CoreMinimal.h"
#include "Item/Public/BaseItem.h"
#include "AmmoBoxItem.generated.h"


UCLASS()
class PROJECTSCH_API AAmmoBoxItem : public ABaseItem
{
	GENERATED_BODY()

public:
	AAmmoBoxItem();
	UPROPERTY(EditAnywhere,Category="Weapon|MaxAmmoCount")
	int32 MaxAmmoCount;	

	virtual void OnPickup(ASCHCharacter* Picker) override;
};
