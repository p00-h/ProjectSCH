
#include "AI/BTTask_PlayDiscoveryAnim.h"
#include "AI/BossDemoCharacter.h"
#include "AIController.h"
#include "Animation/AnimInstance.h"

UBTTask_PlayDiscoveryAnim::UBTTask_PlayDiscoveryAnim()
{
	NodeName = TEXT("Play Discovery Animation");
}

EBTNodeResult::Type UBTTask_PlayDiscoveryAnim::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (AIController) return EBTNodeResult::Failed;

	ABossDemoCharacter* Boss = Cast<ABossDemoCharacter>(AIController->GetPawn());
	if (!Boss) return EBTNodeResult::Failed;

	UAnimInstance* AnimInstance = Boss->GetMesh()->GetAnimInstance();
	if (!AnimInstance) return EBTNodeResult::Failed;

	AnimInstance->Montage_Play(DiscoveryMontage, 1.0f);

	const float Duration = DiscoveryMontage->GetPlayLength();
	FTimerHandle TimerHandle;
	Boss->GetWorldTimerManager().SetTimer(
		TimerHandle,
		[&OwnerComp]()
		{
			OwnerComp.OnTaskFinished(nullptr, EBTNodeResult::Succeeded);
		},
		Duration,
		false
	);

	return EBTNodeResult::InProgress;
}
