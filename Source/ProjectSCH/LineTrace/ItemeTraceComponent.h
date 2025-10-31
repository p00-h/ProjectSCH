#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ItemeTraceComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECTSCH_API UItemeTraceComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UItemeTraceComponent(); 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trace")
	float ItemTranceDistace;

	AActor* PerformLineTrace(bool bDrawLine);

private:
	void DebugDrawLine(const FVector& Start, const FVector& End, FHitResult& HitActor);
};
