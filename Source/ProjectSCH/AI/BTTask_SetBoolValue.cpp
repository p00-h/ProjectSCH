
#include "AI/BTTask_SetBoolValue.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Bool.h"

UBTTask_SetBoolValue::UBTTask_SetBoolValue()
{
	NodeName = TEXT("Set Bool Value");

	// bool 타입 키 필터 설정
	BoolKey.AddBoolFilter(
		this,
		GET_MEMBER_NAME_CHECKED(UBTTask_SetBoolValue, BoolKey)
	);
}

EBTNodeResult::Type UBTTask_SetBoolValue::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();
	if (!Blackboard)
	{
		UE_LOG(LogTemp, Warning, TEXT("[SetBoolValue] Failed to Set Bool Value"));

		return EBTNodeResult::Failed;
	}

	Blackboard->SetValueAsBool(BoolKey.SelectedKeyName, bNewValue);

	UE_LOG(LogTemp, Warning, TEXT("[SetBoolValue] Set %s = %s"), *BoolKey.SelectedKeyName.ToString(), bNewValue ? TEXT("True") : TEXT("False"));

	return EBTNodeResult::Succeeded;
}
