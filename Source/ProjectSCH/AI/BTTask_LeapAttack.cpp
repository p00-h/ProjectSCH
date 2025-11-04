
#include "AI/BTTask_LeapAttack.h"
#include "BossAIController.h"
#include "Boss.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/GameplayStatics.h"

UBTTask_LeapAttack::UBTTask_LeapAttack()
{
	NodeName = TEXT("Leap Attack");
}

EBTNodeResult::Type UBTTask_LeapAttack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AICon = OwnerComp.GetAIOwner();
	if (!AICon) return EBTNodeResult::Failed;

	ABoss* Boss = Cast<ABoss>(AICon->GetPawn());
	if (!Boss) return EBTNodeResult::Failed;

	AActor* Target = Cast<AActor>(OwnerComp.GetBlackboardComponent()->GetValueAsObject(TEXT("TargetActor")));
	if (!Target) return EBTNodeResult::Failed;

	// 도약 가능 여부 체크
	if (Boss->bCanLeapAttack && !Boss->bCanLeap)
	{
		return EBTNodeResult::Failed;
	}

	// LeapAttack() 호출
	Boss->LeapAttack(Target);

	return EBTNodeResult::Succeeded; // 착지 처리는 Boss::Landed()에서 처리
}
