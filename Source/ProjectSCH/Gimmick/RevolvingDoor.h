// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Gimmick/InteractableBase.h"
#include "RevolvingDoor.generated.h"

UCLASS()
class PROJECTSCH_API ARevolvingDoor : public AInteractableBase
{
	GENERATED_BODY()

public:
	ARevolvingDoor();

protected:
	virtual void BeginPlay() override;
	virtual void HandleInteract() override;

private:
	bool bDoorUnlocked = false;

public:
	FORCEINLINE void UnlockDoor() { bDoorUnlocked = true; }
};
