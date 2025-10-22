// Fill out your copyright notice in the Description page of Project Settings.


#include "SCHPlayerController.h"

ASCHPlayerController::ASCHPlayerController() : InputMappingContext(nullptr), MoveAction(nullptr), LookAction(nullptr), SprintAction(nullptr), CrouchAction(nullptr), ProneAction(nullptr)
{
}

void ASCHPlayerController::BeginPlay()
{
	Super::BeginPlay();
}
