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

void UBulletTraceComponent::PerformBulletTrace()
{
	ASCHCharacter* Character = Cast<ASCHCharacter>(GetOwner());
	ASCHPlayerController* PlayerController = Cast<ASCHPlayerController>(Character->GetController());
	if (!PlayerController || !Character) return; 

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
	DebugDrawLine(StartTrace, EndTrace);
#endif

	if (IsHit && HitResult.GetActor())
	{
		DrawDebugSphere(GetWorld(), HitResult.ImpactPoint, 5.0f, 5.0f, FColor::Green, false, 0.3);
		GEngine->AddOnScreenDebugMessage(-1, 2.0, FColor::Green, FString::Printf(TEXT("HitResult Actor: %s"), *HitResult.GetActor()->GetName()));
	}
}

void UBulletTraceComponent::DebugDrawLine(const FVector& Start, const FVector& End )
{
	DrawDebugLine(GetWorld(), Start, End, FColor::Blue, false, 0.05f, 0, 0.1f);
}

