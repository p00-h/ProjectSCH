// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Gimmick/InteractableBase.h"
#include "ElectricPower.generated.h"

class AElevator;

UCLASS()
class PROJECTSCH_API AElectricPower : public AInteractableBase
{
	GENERATED_BODY()

public:
	AElectricPower();

protected:
	UPROPERTY(EditAnywhere, Category="Interaction")
	AElevator* TargetElevator;

	UPROPERTY(EditAnywhere, Category="Interaction")
	class AJunctionBox* TargetJunctionBox;
	
	bool bActivated = false;

	virtual void BeginPlay() override;
	virtual void HandleInteract() override;
};
