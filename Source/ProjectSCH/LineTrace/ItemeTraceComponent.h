#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ItemeTraceComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECTSCH_API UItemeTraceComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemTrace")
	float TranceDistace = 300.0f;
	AActor* PerformLineTrace(bool bDrawLine);

private:
	void DebugDrawLine(const FVector& Start, const FVector& End, FHitResult& HitActor);
};
