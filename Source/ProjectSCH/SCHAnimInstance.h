#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "SCHAnimInstance.generated.h"

UCLASS()
class PROJECTSCH_API USCHAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
	UAnimMontage* G_ShotMontage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
	UAnimMontage* P_ShotMontage;

};
