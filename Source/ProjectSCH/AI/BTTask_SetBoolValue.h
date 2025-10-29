
#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_SetBoolValue.generated.h"


UCLASS()
class PROJECTSCH_API UBTTask_SetBoolValue : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTTask_SetBoolValue();

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	struct FBlackboardKeySelector BoolKey;

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	bool bNewValue;
};
