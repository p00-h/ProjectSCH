
#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_LeapAttack.generated.h"


UCLASS()
class PROJECTSCH_API UBTTask_LeapAttack : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTask_LeapAttack();

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	
};
