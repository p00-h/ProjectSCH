#include "LineTrace/BulletTraceComponent.h"
#include "Controller/SCHPlayerController.h"
#include "Character/SCHCharacter.h"

UBulletTraceComponent::UBulletTraceComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	TraceDistance = 1000.0f; 
}


void UBulletTraceComponent::BeginPlay()
{
	Super::BeginPlay();
}

AActor* UBulletTraceComponent::PerformBulletTrace(bool bDrawLine, float rebound)
{
	ASCHCharacter* Character = Cast<ASCHCharacter>(GetOwner());
	ASCHPlayerController* PlayerController = Cast<ASCHPlayerController>(Character->GetController());
	if (!PlayerController || !Character) return nullptr; 

	FVector CameraLocation = PlayerController->PlayerCameraManager->GetCameraLocation();
	FRotator CameraRotation = PlayerController->PlayerCameraManager->GetCameraRotation(); 

	FVector StartTrace = CameraLocation; 
	FVector EndTrace = StartTrace + (CameraRotation.Vector() * TraceDistance);

	FCollisionQueryParams Parms;
	Parms.AddIgnoredActor(Character);


	FCollisionObjectQueryParams ObjParms; 
	ObjParms.AddObjectTypesToQuery(ECC_Pawn);

	FHitResult HitResult; 

	bool IsHit = GetWorld()->LineTraceSingleByObjectType(HitResult, StartTrace, EndTrace, ObjParms,Parms);

#if WITH_EDITOR
	if (bDrawLine)
	{
		StartTrace.Y += rebound;
		EndTrace.Y += rebound;
		DebugDrawLine(StartTrace, EndTrace, HitResult);
	}
#endif

	if (IsHit && HitResult.GetActor())
	{
		return HitResult.GetActor(); 
	}
	return nullptr; 
}

void UBulletTraceComponent::DebugDrawLine(const FVector& Start, const FVector& End ,FHitResult& HitActor)
{
	DrawDebugLine(GetWorld(), Start, End, FColor::Blue, false, 0.05f, 0, 0.1f);

	if (HitActor.GetActor())
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0, FColor::Green, FString::Printf(TEXT("HitResult Actor: %s"), *HitActor.GetActor()->GetName()));
		DrawDebugSphere(GetWorld(), HitActor.ImpactPoint, 5.0f, 5.0f, FColor::Green, false, 0.3);
	}
}

