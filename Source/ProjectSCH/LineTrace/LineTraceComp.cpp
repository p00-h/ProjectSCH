#include "LineTrace/LineTraceComp.h"
#include "Controller/SCHPlayerController.h"

ULineTraceComp::ULineTraceComp()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void ULineTraceComp::PerformLineTrace()
{
	ASCHPlayerController* PlayerController = Cast<ASCHPlayerController>(GetOwner());

	if (!PlayerController) return;

	FVector CameraLocation = PlayerController->PlayerCameraManager->GetCameraLocation();
	FVector CameraForward = PlayerController->PlayerCameraManager->GetActorForwardVector();
	/*FRotator CameraRotation = PlayerController->PlayerCameraManager->GetCameraRotation();*/
	FVector StartTrace = CameraLocation;
	FVector EndTrace = StartTrace * (CameraForward * TranceDistace);

	FHitResult HitResult;

	FCollisionQueryParams Parms;
	Parms.AddIgnoredActor(PlayerController->GetOwner());

	//충돌체 판별 - 채널(v) / 오브젝트 타입 
	bool IsHit = GetWorld()->LineTraceSingleByChannel(HitResult, StartTrace, EndTrace, ECC_Visibility, Parms);
	
#if WITH_EDITOR
	DebugDrawLine(StartTrace, EndTrace);
#endif

	if (IsHit && HitResult.GetActor()) {
		GEngine->AddOnScreenDebugMessage(-1, 2.0, FColor::Green, FString::Printf(TEXT("HitResult Actor: %s"),*HitResult.GetActor()->GetName()));
	}
}
void ULineTraceComp::DebugDrawLine(const FVector& Start, const FVector& End)
{
	DrawDebugLine(GetWorld(), Start, End, FColor::Red,false, 0.1f, 0, 0.1f);
}

