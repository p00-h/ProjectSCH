// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/BTTask_SetMovementSpeed.h"
#include "AI/BossAIController.h"
#include "AI/BossDemoCharacter.h"
#include "AIController.h"

UBTTask_SetMovementSpeed::UBTTask_SetMovementSpeed()
{
	NodeName = TEXT("Set Movement Speed");

	SpeedToSet = EMovementSpeed::Walk;
}

EBTNodeResult::Type UBTTask_SetMovementSpeed::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController)
	{
		return EBTNodeResult::Failed;
	}

	ABossDemoCharacter* BossPawn = Cast<ABossDemoCharacter>(AIController->GetPawn());
	if (!BossPawn)
	{
		return EBTNodeResult::Failed;
	}

	// 걷기 / 달리기 속도 불러오기
	float TargetSpeed = (SpeedToSet == EMovementSpeed::Run) ? BossPawn->RunSpeed : BossPawn->WalkSpeed;

	BossPawn->SetMovementSpeed(TargetSpeed);

	return EBTNodeResult::Succeeded;
}



