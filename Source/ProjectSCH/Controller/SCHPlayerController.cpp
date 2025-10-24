// Fill out your copyright notice in the Description page of Project Settings.


#include "SCHPlayerController.h"
#include "EnhancedInputSubsystems.h"

ASCHPlayerController::ASCHPlayerController() : 
	InputMappingContext(nullptr), 
	WalkAction(nullptr), 
	LookAction(nullptr), 
	SprintAction(nullptr), 
	CrouchAction(nullptr), 
	ProneAction(nullptr), 
	ReloadAction(nullptr), 
	ZoomAction(nullptr), 
	FireAction(nullptr)
{
}

void ASCHPlayerController::BeginPlay()
{
	Super::BeginPlay();
	if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			if (InputMappingContext)
			{
				Subsystem->AddMappingContext(InputMappingContext, 0);
			}
		}
	}
}
