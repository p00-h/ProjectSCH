
#include "AI/BTTask_SetIntValue.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Int.h"

UBTTask_SetIntValue::UBTTask_SetIntValue()
{
    NodeName = TEXT("Set Int Value");

    // 해당 Key 값으로 Int(정수)타입만 받도록 필터 설정
    IntKey.AddIntFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_SetIntValue, IntKey));
}

EBTNodeResult::Type UBTTask_SetIntValue::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    if (UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent())
    {
        BB->SetValueAsInt(IntKey.SelectedKeyName, Value);
        return EBTNodeResult::Succeeded;
    }
    return EBTNodeResult::Failed;
}