// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UInteractPromptWidget.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSCH_API UUInteractPromptWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	// C++에서 호출 → BP에서 구현
	UFUNCTION(BlueprintImplementableEvent, Category="Prompt")
	void OnSetMessage(const FText& InText);

	UFUNCTION(BlueprintImplementableEvent, Category="Prompt")
	void OnShow();

	UFUNCTION(BlueprintImplementableEvent, Category="Prompt")
	void OnHide();
};
