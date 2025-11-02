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
	
	AActor* PerformBulletTrace(bool bDrawLine, FHitResult& HitActor, FVector& dir);
	void DebugDrawLine(const FVector& Start, const FVector& End, FHitResult& , bool bHit);
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Trace")
	float BulletTraceDistance; 

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spread")
	float StateSpreadAngle;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spread")
	float SpreadAngle_ADS; 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spread")
	float RecoverSpeed; 
	
	UFUNCTION()
	float GetSpreadAngle() const; 
	
};
