#include "LineTrace/ItemeTraceComponent.h"
#include "Controller/SCHPlayerController.h"
#include "Character/SCHCharacter.h"

UItemeTraceComponent::UItemeTraceComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}
AActor* UItemeTraceComponent::PerformLineTrace()
{
	ASCHCharacter* Character = Cast<ASCHCharacter>(GetOwner());
	ASCHPlayerController* PlayerController = Cast<ASCHPlayerController>(Character->GetController());
	if (!PlayerController) return nullptr;

	FVector CameraLocation = PlayerController->PlayerCameraManager->GetCameraLocation();
	FRotator CameraRotation = PlayerController->PlayerCameraManager->GetCameraRotation();
	FVector StartTrace = CameraLocation;
	FVector EndTrace = StartTrace + (CameraRotation.Vector() * TranceDistace);

	FHitResult HitResult;

	FCollisionQueryParams Parms;
	Parms.AddIgnoredActor(Character);

	//LineTrace ±¸Çö 
	bool IsHit = GetWorld()->LineTraceSingleByObjectType(HitResult, StartTrace, EndTrace, ECC_GameTraceChannel2, Parms);
#if WITH_EDITOR
	DebugDrawLine(StartTrace, EndTrace);
#endif

	if (IsHit && HitResult.GetActor()) {
		GEngine->AddOnScreenDebugMessage(-1, 2.0, FColor::Green, FString::Printf(TEXT("HitResult Actor: %s"), *HitResult.GetActor()->GetName()));
		return HitResult.GetActor();
	}
	return nullptr;
}
void UItemeTraceComponent::DebugDrawLine(const FVector& Start, const FVector& End)
{
	DrawDebugLine(GetWorld(), Start, End, FColor::Red, false, 0.1f, 0, 0.1f);
}
