// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "InteractableInterface.generated.h"

UINTERFACE(MinimalAPI)
class UInteractableInterface : public UInterface
{
	GENERATED_BODY()
};

class PROJECTSCH_API IInteractableInterface
{
	GENERATED_BODY()

public:
	virtual void HandleInteract() = 0;

	virtual void HandleMoveUp() {}
	virtual void HandleMoveDown() {}

	virtual void OnPlayerEnter(AActor* OtherActor) = 0;

	virtual void OnPlayerExit(AActor* OtherActor) = 0;

	virtual void ShowInteractUI(bool bShow) = 0;
};
