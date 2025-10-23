// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/PlayerDemoController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"

APlayerDemoController::APlayerDemoController() : InputMappingContext(nullptr), MoveAction(nullptr), LookAction(nullptr), SprintAction(nullptr), CrouchAction(nullptr), ProneAction(nullptr)
{
}

void APlayerDemoController::BeginPlay()
{
	Super::BeginPlay(); //

	// Enhanced Input Subsystem을 가져옵니다.
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (Subsystem && InputMappingContext)
	{
		// (필수!) IMC를 등록합니다.
		Subsystem->AddMappingContext(InputMappingContext, 0);
		UE_LOG(LogTemp, Warning, TEXT("Add Mapping Context success"));
	}
}
