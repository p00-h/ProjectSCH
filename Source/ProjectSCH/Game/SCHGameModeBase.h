// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "SCHGameModeBase.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSCH_API ASCHGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	ASCHGameModeBase();

protected:
	virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;
};
