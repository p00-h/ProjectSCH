
#include "AI/BTTask_IncrementIntCount.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTreeComponent.h"

UBTTask_IncrementIntCount::UBTTask_IncrementIntCount()
{
	NodeName = TEXT("Increment Int");
}

EBTNodeResult::Type UBTTask_IncrementIntCount::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();
	if (Blackboard)
	{
		const int32 CurrentKeyCount = Blackboard->GetValueAsInt(IntKey.SelectedKeyName);
		Blackboard->SetValueAsInt(IntKey.SelectedKeyName, CurrentKeyCount + 1);

		UE_LOG(LogTemp, Warning, TEXT("[IncrementIntCount] Success Increment Count"));

		return EBTNodeResult::Succeeded; // 성공
	}

	return EBTNodeResult::Failed; // 실패

	UE_LOG(LogTemp, Warning, TEXT("[IncrementIntCount] Failed Increment Count"));
}
