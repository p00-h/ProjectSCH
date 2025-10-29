
#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_PlayDiscoveryAnim.generated.h"

UCLASS()
class PROJECTSCH_API UBTTask_PlayDiscoveryAnim : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTTask_PlayDiscoveryAnim();

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemody) override;

	UPROPERTY(EditAnywhere, Category = "Animation")
	UAnimMontage* DiscoveryMontage;	
};
