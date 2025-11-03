#include "LineTrace/BulletTraceComponent.h"
#include "Controller/SCHPlayerController.h"
#include "Character/SCHCharacter.h"

UBulletTraceComponent::UBulletTraceComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	BulletTraceDistance = 1500.0f;
	BaseSpreadAngle = 2.3f; 
}

AActor* UBulletTraceComponent::PerformBulletTrace(bool bDrawLine,FHitResult& HitActor, FVector& dir)
{
	ASCHCharacter* Character = Cast<ASCHCharacter>(GetOwner());
	ASCHPlayerController* PlayerController = Cast<ASCHPlayerController>(Character->GetController());

	if (!PlayerController || !Character) return nullptr;

	//Weapon Muzzle Socket 몄由  
	const FName MuzzleSocket(TEXT("muzzle_socket"));
	if (!Character->EquipWeaponMesh->DoesSocketExist(MuzzleSocket)) return nullptr;

	FVector CameraLocation; 
	FRotator CameraRotation; 
	//GetPlayerViewPoint() 대 CameraManager  移/� 怨 -> CameraLoc, CameraRot 
	PlayerController->GetPlayerViewPoint(CameraLocation, CameraRotation);

	//移대 � 諛⑺λ깹 - Spread
	FVector AimDir = CameraRotation.Vector();

	const FVector CameraStart = CameraLocation;

	float SpreadMul = Character->GetSpreadMulByState(); 
	StateSpreadAngle = SpreadMul * BaseSpreadAngle;
	//랜덤 방향으로의 방향 벡터 - Spread
	FVector ShotDirCam = FMath::VRandCone(AimDir, FMath::DegreesToRadians(StateSpreadAngle));
	/*const FVector CameraEnd = CameraStart + (CameraRotation.Vector() * BulletTraceDistance);*/

	FVector CameraEnd = CameraLocation + (ShotDirCam * BulletTraceDistance);

	FHitResult AimHit; 
	FCollisionQueryParams AimParms(TEXT("AimTrace"));//TraceTag : AimTrace 
	AimParms.AddIgnoredActor(Character);

	//Camera 湲곗 몃댁ㅻ� 癒쇱  -> Block(Hit) 移瑜 AimPoint ㅼ  
	const bool bAimBlocked = GetWorld()->LineTraceSingleByChannel(AimHit, CameraStart, CameraEnd, ECC_GameTraceChannel1, AimParms);
	//bAimBlocked true => 몃 吏�  ъ명 ㅼ /false => 湲곗〈 移대  � 湲곗.
	const FVector AimPoint = bAimBlocked ? AimHit.ImpactPoint : CameraEnd;

	//Muzzle Socket LineTrace 援ы - ㅼ ъ 
	const FVector MuzzleLocation = Character->EquipWeaponMesh->GetSocketLocation(MuzzleSocket);
	//AimPoint - MuzzleLocation = FVector //.GetSafeNormal() �洹 諛⑺λ깹
	const FVector ShotDir = (AimPoint - MuzzleLocation).GetSafeNormal(); 
	const FVector ShotEnd = MuzzleLocation + (ShotDir * BulletTraceDistance);

	FHitResult ShotHit;

	FCollisionQueryParams ShotParms(TEXT("BulletTrace"));//TraceTag : BulletTrace  
	ShotParms.AddIgnoredActor(Character);
	//Muzzle_Socket -> AimPoint 諛⑺μ쇰 諛 
	const bool bHit = GetWorld()->LineTraceSingleByChannel(ShotHit, MuzzleLocation, ShotEnd, ECC_GameTraceChannel1, ShotParms);
	
	//TakeDamage() 寃⑥ 몄 
	dir = ShotDir;
	HitActor = ShotHit;

#if WITH_EDITOR
	if (bDrawLine)
	{
		//Hit true => Hit吏� ъ명몃�, false => ш굅由  
		DebugDrawLine(MuzzleLocation, bHit ? ShotHit.ImpactPoint : ShotEnd, ShotHit, bHit);
	}
#endif

	if (bHit && ShotHit.GetActor())
	{
		return ShotHit.GetActor();
	}
	return nullptr; 
}

void UBulletTraceComponent::DebugDrawLine(const FVector& Start, const FVector& End ,FHitResult& HitActor, bool bHit)
{
	DrawDebugLine(GetWorld(), Start, bHit ? HitActor.ImpactPoint : End, bHit ? FColor::Red : FColor::Green, false, 2.0f, 0, 1.0f);

	if (HitActor.GetActor())
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0, FColor::Green, FString::Printf(TEXT("HitResult Actor: %s"), *HitActor.GetActor()->GetName()));
		DrawDebugSphere(GetWorld(), End, 8.f, 8.f, FColor::Cyan, false, 1.5f); 
	}
}

float UBulletTraceComponent::GetSpreadAngle() const
{
	if (ASCHCharacter* Character = Cast<ASCHCharacter>(GetOwner()))
	{
		if (Character->IsZoom)
		{
			return 0.5f; 
		}
		if (Character->bWalk)
		{
			return 1.0f; 
		}
	}
	return 0;
}