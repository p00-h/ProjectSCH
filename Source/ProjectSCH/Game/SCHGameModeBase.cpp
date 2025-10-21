// Fill out your copyright notice in the Description page of Project Settings.


#include "SCHGameModeBase.h"

#include "Controller/SCHPlayerController.h"

ASCHGameModeBase::ASCHGameModeBase()
{
	PlayerControllerClass =	ASCHPlayerController::StaticClass();
}
