#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "LineTraceComp.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECTSCH_API ULineTraceComp : public UActorComponent
{
	GENERATED_BODY()

public:	
	ULineTraceComp();

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category="LineTrace")
	float TranceDistace = 300.0f; 
		
	void PerformLineTrace(); 
	void DebugDrawLine(const FVector& Start, const FVector& End);
};
