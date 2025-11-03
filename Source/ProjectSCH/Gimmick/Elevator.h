// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Gimmick/InteractableBase.h"
#include "Elevator.generated.h"

UCLASS()
class PROJECTSCH_API AElevator : public AInteractableBase
{
	GENERATED_BODY()

public:
	AElevator();

	void ActivateElevator();

protected:
	bool bActivated = false;
	bool bUsedOnce = false;

	virtual void BeginPlay() override;
	virtual void HandleInteract() override;
};
