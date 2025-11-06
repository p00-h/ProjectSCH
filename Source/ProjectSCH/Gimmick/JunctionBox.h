// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Gimmick/InteractableBase.h"
#include "JunctionBox.generated.h"

UCLASS()
class PROJECTSCH_API AJunctionBox : public AInteractableBase
{
	GENERATED_BODY()

public:
	AJunctionBox();

protected:
	virtual void BeginPlay() override;
	virtual void HandleInteract() override;

private:
	bool bPowered = false;

public:
	UPROPERTY(EditAnywhere, Category="Interaction")
	class ARevolvingDoor* TargetRevolvingDoor;
	
	FORCEINLINE void SetPowered(bool bState) { bPowered = bState; }
	void UpdateInteractText(const FString& NewText);
};