#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BulletTraceComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECTSCH_API UBulletTraceComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UBulletTraceComponent();

	virtual void BeginPlay() override;
	
	void PerformBulletTrace(); 
	void DebugDrawLine(const FVector& Start, const FVector& End);
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Trace")
	float TraceDistance; 
};
