#include "LineTrace/ItemeTraceComponent.h"
#include "Controller/SCHPlayerController.h"
#include "Character/SCHCharacter.h"

UItemeTraceComponent::UItemeTraceComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	ItemTranceDistace = 300.0f; 
}

AActor* UItemeTraceComponent::PerformLineTrace(bool bDrawLine)
{
	ASCHCharacter* Character = Cast<ASCHCharacter>(GetOwner());
	ASCHPlayerController* PlayerController = Cast<ASCHPlayerController>(Character->GetController());

	if (!PlayerController) return nullptr;

	FVector CameraLocation = PlayerController->PlayerCameraManager->GetCameraLocation();
	FRotator CameraRotation = PlayerController->PlayerCameraManager->GetCameraRotation();

	FVector StartTrace = CameraLocation;
	FVector EndTrace = StartTrace + (CameraRotation.Vector() * ItemTranceDistace);

	FHitResult HitResult;

	FCollisionQueryParams Parms;
	Parms.AddIgnoredActor(Character);

	bool IsHit = GetWorld()->LineTraceSingleByObjectType(HitResult, StartTrace, EndTrace, ECC_GameTraceChannel2, Parms);

#if WITH_EDITOR
	if (bDrawLine)
	{
		DebugDrawLine(StartTrace, EndTrace,HitResult);
	}
#endif

	if (IsHit && HitResult.GetActor()) {
		return HitResult.GetActor();
	}
	return nullptr;
}

void UItemeTraceComponent::DebugDrawLine(const FVector& Start, const FVector& End, FHitResult& HitActor)
{
	if (HitActor.GetActor()) {
		GEngine->AddOnScreenDebugMessage(-1, 2.0, FColor::Green, FString::Printf(TEXT("HitResult Actor: %s"), *HitActor.GetActor()->GetName()));
	}
	DrawDebugLine(GetWorld(), Start, End, FColor::Red, false, 0.01f, 0, 0.1f);
}
