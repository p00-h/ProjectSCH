#pragma once

#include "CoreMinimal.h"
#include "Item/Public/BaseItem.h"
#include "PickupWeapon.generated.h"

class UCapsuleComponent;


UCLASS()
class PROJECTSCH_API APickupWeapon : public ABaseItem
{
	GENERATED_BODY()
public:
	APickupWeapon(); 

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	USkeletalMeshComponent* SkeletalMesh;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MAG")
	UStaticMeshComponent* MAG;


	UPROPERTY(EditAnywhere)
	TObjectPtr<UAnimMontage> P_RaiseMontage;
	virtual void OnPickup(ASCHCharacter* Picker) override;

};
