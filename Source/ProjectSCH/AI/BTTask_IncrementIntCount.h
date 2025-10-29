
#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_IncrementIntCount.generated.h"


UCLASS()
class PROJECTSCH_API UBTTask_IncrementIntCount : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTTask_IncrementIntCount();

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	struct FBlackboardKeySelector IntKey;
};
