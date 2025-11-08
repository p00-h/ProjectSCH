// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UInteractPromptWidget.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSCH_API UInteractPromptWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintImplementableEvent, Category="Prompt")
	void OnSetMessage(const FString& Message);

	UFUNCTION(BlueprintImplementableEvent, Category="Prompt")
	void OnShow();

	UFUNCTION(BlueprintImplementableEvent, Category="Prompt")
	void OnHide();
};