// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/BTDecorator_IsInRange.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"
#include "GameFramework/Actor.h"

UBTDecorator_IsInRange::UBTDecorator_IsInRange()
{
	NodeName = TEXT("Is In Range");
}

bool UBTDecorator_IsInRange::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();
	if (!AIController || !Blackboard)
	{
		return false;
	}

	// 자기 자신(Pawn) 불러오기
	APawn* MyPawn = AIController->GetPawn();
	if (!MyPawn)
	{
		return false;
	}

	// Blackboard 내의 Target Actor 불러오기
	// GetSelectedBlackboardKey() - BTDecorator_BlackboardBase 함수
	AActor* TargetActor = Cast<AActor>(Blackboard->GetValueAsObject(GetSelectedBlackboardKey()));
	if (!TargetActor)
	{
		return false;
	}

	// MyPawn과 Target Actor 사이 거리 구하기 
	const float Distance = FVector::Dist2D(MyPawn->GetActorLocation(), TargetActor->GetActorLocation());

	// 공격 가능 여부 판단
	bool bIsInRange = (Distance <= AttackRange);

	UE_LOG(LogTemp, Warning, TEXT("Target Distance: %.1f, IsInRange : %s"), Distance, bIsInRange ? TEXT("True") : TEXT("False"));

	return bIsInRange;
}