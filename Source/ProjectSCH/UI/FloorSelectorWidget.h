// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "FloorSelectorWidget.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSCH_API UFloorSelectorWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintImplementableEvent, Category="FloorSelector")
	void OnSetOptions(const TArray<FString>& Options, int32 CurrentIndex);

	UFUNCTION(BlueprintImplementableEvent, Category="FloorSelector")
	void OnMoveIndex(int32 NewIndex);
	
};
