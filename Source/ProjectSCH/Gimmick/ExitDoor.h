// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Gimmick/InteractableBase.h"
#include "ExitDoor.generated.h"

UCLASS()
class PROJECTSCH_API AExitDoor : public AInteractableBase
{
	GENERATED_BODY()

public:
	AExitDoor();

protected:
	FName CurrentLevelName;
	TArray<FString> AvailableFloors;
	int32 CurrentSelectionIndex = 0;

	virtual void BeginPlay() override;
	virtual void HandleInteract() override;
	void RestorePlayerControl();
	virtual void HandleMoveUp() override;
	virtual void HandleMoveDown() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	void UpdateFloorSelectionText();
	void ConfirmFloorSelection();
};
