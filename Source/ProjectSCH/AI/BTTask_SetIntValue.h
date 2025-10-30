
#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_SetIntValue.generated.h"

UCLASS()
class PROJECTSCH_API UBTTask_SetIntValue : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTTask_SetIntValue();

protected:
    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

    // Int 키
    UPROPERTY(EditAnywhere, Category = "Blackboard")
    struct FBlackboardKeySelector IntKey;

    // 셋팅할 Int 값
    UPROPERTY(EditAnywhere, Category = "Blackboard")
    int32 Value = 0;
};
