// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/BTTask_ClearInvestigating.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTTask_ClearInvestigating::UBTTask_ClearInvestigating()
{
	NodeName = TEXT("Clear Investigating Flag");
}

EBTNodeResult::Type UBTTask_ClearInvestigating::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	UBlackboardComponent* BlackboardComponent = OwnerComp.GetBlackboardComponent();
	if (BlackboardComponent)
	{
		BlackboardComponent->SetValueAsBool("IsInvestigating", false);

		UE_LOG(LogTemp, Warning, TEXT("[ClearInvestigating] Clear Investigating Flag"));

		return EBTNodeResult::Succeeded; // 성공
	}

	return EBTNodeResult::Failed; // 실패

	UE_LOG(LogTemp, Error, TEXT("[ClearInvestigating] Fail Investigating Flag"));
}