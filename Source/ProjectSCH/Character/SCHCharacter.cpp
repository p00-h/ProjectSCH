#include "Character/SCHCharacter.h"
#include "Controller/SCHPlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/SpotLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "LineTrace/BulletTraceComponent.h"
#include "LineTrace/ItemeTraceComponent.h"
#include "Item/Public/BaseItem.h"
#include "Item/Public/AmmoBoxItem.h"

ASCHCharacter::ASCHCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(GetCapsuleComponent());
	SpringArm->bUsePawnControlRotation = true;
	SpringArm->bDoCollisionTest = false;
	SpringArm->ProbeSize = 12.0f;
	SpringArm->ProbeChannel = ECC_Camera;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);

	SkeletalComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalComp"));
	SkeletalComp->SetupAttachment(Camera);

	EquipWeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("EquipWeaponMesh"));
	EquipWeaponMesh->SetupAttachment(SkeletalComp, TEXT("WeaponSocket"));
	EquipWeaponMesh->SetVisibility(false);

	PistolLightMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PistolLight"));
	PistolLightMesh->SetupAttachment(EquipWeaponMesh);
	PistolLightMesh->SetVisibility(false);

	HandLight = CreateDefaultSubobject<USpotLightComponent>(TEXT("HandLight"));
	HandLight->SetupAttachment(EquipWeaponMesh, TEXT("PistolLight"));
	HandLight->SetVisibility(false);

	BulletTraceComponent = CreateDefaultSubobject<UBulletTraceComponent>(TEXT("BulletTraceComp"));
	ItemeTraceComponent = CreateDefaultSubobject<UItemeTraceComponent>(TEXT("LineTraceComp"));

	//카메라 1개로 테스트 진행을 위해 주석 처리
	//ZoomCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("ZoomCamera"));
	//ZoomCamera->SetupAttachment(GetCapsuleComponent());
	//ZoomCamera->bUsePawnControlRotation = true;

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = true;
	bUseControllerRotationRoll = false;

	DelayBeforeBlink = 0.5f;
	BlinkDuration = 2.f;
	BlinkInterval = 0.1f;

	bEndStateOn = true;
	IsBlinking = false;
	LightOn = false;

	WalkSpeed = 200.f;
	SprintSpeed = 450.f;
	CrouchSpeed = 130.f;
	ProneSpeed = 100.f;
	CrouchEyeOffset = FVector(0.f);
	MouseSpeed = 20.f;

	// 앉기 관련 변수 초기화
	DefaultHalfHeight = 96.f;
	CrouchedHalfHeight = 40.f;
	CapsuleInterpSpeed = 10.f;
	TargetHalfHeight = 0.f;
	bIsCrouchingSmooth = false;
	CrouchedHalfHeight = 40.f;

	NearByItem = nullptr;
	MaxAmmoCount = 7;
	CurrentAmmoCount = 0;

	//Zoom
	DefaultFOV = 90.f; // 기본시야
	ZoomFOV = 70.f;  // 줌 시야
	ZoomSpeed = 20.f; // 전환 속도
	IsZoom = false; // 줌 상태
}

void ASCHCharacter::BeginPlay()
{
	Super::BeginPlay();
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	GetCapsuleComponent()->SetCollisionResponseToChannel(
		//Collision Profile -> Item Channel에 대해 Overlap  
		ECC_GameTraceChannel2,
		ECollisionResponse::ECR_Overlap
	);

	if (HandLight)
	{
		HandLight->SetVisibility(false);
		LightOn = false;
	}

	UCharacterMovementComponent* MoveComp = GetCharacterMovement();
	if (MoveComp)
	{
		MoveComp->BrakingDecelerationWalking = 800.f;
		MoveComp->BrakingFrictionFactor = 0.8f;
		MoveComp->GroundFriction = 5.0f;
		MoveComp->MaxAcceleration = 800.f;
	}

	UCapsuleComponent* Capsule = GetCapsuleComponent();
	if (Capsule)
	{
		DefaultHalfHeight = Capsule->GetUnscaledCapsuleHalfHeight();
		CurrentHalfHeight = DefaultHalfHeight;
		TargetHalfHeight = DefaultHalfHeight;
	}

	if (ZoomCamera)
	{
		//DefaultFOV = ZoomCamera->FieldOfView;
		DefaultFOV = Camera->FieldOfView;
	}
}

void ASCHCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	UCapsuleComponent* Capsule = GetCapsuleComponent();
	if (Capsule)
	{
		CurrentHalfHeight = FMath::FInterpTo(CurrentHalfHeight, TargetHalfHeight, DeltaTime, CapsuleInterpSpeed);
		Capsule->SetCapsuleHalfHeight(CurrentHalfHeight, true);

		FRotator FixedRot = Capsule->GetComponentRotation();
		FixedRot.Pitch = 0.f;
		FixedRot.Roll = 0.f;
		Capsule->SetWorldRotation(FixedRot);
	}

	float TargetFOV = IsZoom ? ZoomFOV : DefaultFOV;
	float NewFOV = FMath::FInterpTo(Camera->FieldOfView, TargetFOV, DeltaTime, ZoomSpeed);
	//ZoomCamera->SetFieldOfView(NewFOV);
	Camera->SetFieldOfView(NewFOV);
}

void ASCHCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (ASCHPlayerController* PlayerController = Cast<ASCHPlayerController>(GetController()))
		{
			if (PlayerController->WalkAction)
			{
				EnhancedInput->BindAction(PlayerController->WalkAction, ETriggerEvent::Triggered, this, &ASCHCharacter::Walk);
			}
			
			if (PlayerController->LookAction)
			{
				EnhancedInput->BindAction(PlayerController->LookAction, ETriggerEvent::Triggered, this, &ASCHCharacter::Look);
			}

			if (PlayerController->SprintAction)
			{
				EnhancedInput->BindAction(PlayerController->SprintAction, ETriggerEvent::Started, this, &ASCHCharacter::SprintStart);
				EnhancedInput->BindAction(PlayerController->SprintAction, ETriggerEvent::Completed, this, &ASCHCharacter::SprintEnd);
			}

			if (PlayerController->CrouchAction)
			{
				EnhancedInput->BindAction(PlayerController->CrouchAction, ETriggerEvent::Started, this, &ASCHCharacter::CrouchStart);
				EnhancedInput->BindAction(PlayerController->CrouchAction, ETriggerEvent::Completed, this, &ASCHCharacter::CrouchEnd);
			}
			
			if (PlayerController->ProneAction)
			{
				EnhancedInput->BindAction(PlayerController->ProneAction, ETriggerEvent::Started, this, &ASCHCharacter::ProneStart);
				EnhancedInput->BindAction(PlayerController->ProneAction, ETriggerEvent::Completed, this, &ASCHCharacter::ProneEnd);
			}

			if (PlayerController->PickUpAction)
			{
				EnhancedInput->BindAction(PlayerController->PickUpAction, ETriggerEvent::Started, this, &ASCHCharacter::PickUp);
			}

			if (PlayerController->FireAction)
			{
				EnhancedInput->BindAction(PlayerController->FireAction, ETriggerEvent::Started, this, &ASCHCharacter::Fire);
			}

			if (PlayerController->ReloadAction)
			{
				EnhancedInput->BindAction(PlayerController->ReloadAction, ETriggerEvent::Started, this, &ASCHCharacter::Reload);
			}

			if (PlayerController->ZoomAction)
			{
				EnhancedInput->BindAction(PlayerController->ZoomAction, ETriggerEvent::Started, this, &ASCHCharacter::Zoom);
				//EnhancedInput->BindAction(PlayerController->ZoomAction, ETriggerEvent::Completed, this, &ASCHCharacter::ZoomEnd);
			}
		}
	}
}

void ASCHCharacter::Walk(const FInputActionValue& Value)
{
	FVector2D MoveInput = Value.Get<FVector2D>();

	if (Controller == nullptr) return;

	const FRotator ControlRot = Controller->GetControlRotation();
	const FRotator YawRot(0.f, ControlRot.Yaw, 0.f);

	const FVector ForwardDir = FRotationMatrix(YawRot).GetUnitAxis(EAxis::X);
	const FVector RightDir = FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y);

	if (!FMath::IsNearlyZero(MoveInput.Y))
	{
		AddMovementInput(ForwardDir, MoveInput.Y);
	}
	if (!FMath::IsNearlyZero(MoveInput.X))
	{
		AddMovementInput(RightDir, MoveInput.X);
	}
}

void ASCHCharacter::Look(const FInputActionValue& Value)
{
	FVector2D LookInput = Value.Get<FVector2D>();
	AddControllerYawInput(LookInput.X * GetWorld()->DeltaTimeSeconds * MouseSpeed);
	AddControllerPitchInput(LookInput.Y * GetWorld()->DeltaTimeSeconds * MouseSpeed);
}

void ASCHCharacter::SprintStart(const FInputActionValue& Value)
{
	if (GetCharacterMovement())
	{
		GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
	}
}

void ASCHCharacter::SprintEnd(const FInputActionValue& Value)
{
	if (GetCharacterMovement())
	{
		GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	}
}

void ASCHCharacter::CrouchStart(const FInputActionValue& Value)
{
	if (GetCharacterMovement())
	{
		GetCharacterMovement()->MaxWalkSpeed = CrouchSpeed;
	}

	TargetHalfHeight = CrouchedHalfHeight;
	bIsCrouchingSmooth = true;
	bIsCrouched = true;
}

void ASCHCharacter::CrouchEnd(const FInputActionValue& Value)
{
	if (GetCharacterMovement())
	{
		GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	}

	TargetHalfHeight = DefaultHalfHeight;
	bIsCrouchingSmooth = false;
	bIsCrouched = false;
}

void ASCHCharacter::ProneStart(const FInputActionValue& Value)
{
	if (GetCharacterMovement())
	{
		GetCharacterMovement()->MaxWalkSpeed = ProneSpeed;
	}
}

void ASCHCharacter::ProneEnd(const FInputActionValue& Value)
{
	if (GetCharacterMovement())
	{
		GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	}
}

void ASCHCharacter::PickUp(const FInputActionValue& Value)
{
	if (!NearByItem) return;
	//Overlap Event 발생 && ItemLineTrace 충돌했을 때 
	AActor* HitActor = ItemeTraceComponent->PerformLineTrace(); 
	ABaseItem* LookItem = Cast<ABaseItem>(HitActor);
	
	if (NearByItem == LookItem)
	{
		NearByItem->OnPickup(this);
		NearByItem = nullptr;
	}
}

void ASCHCharacter::Fire(const FInputActionValue& Value)
{
	UAnimInstance* AnimArmInstance = SkeletalComp->GetAnimInstance();
	UAnimInstance* AnimGunInstance = EquipWeaponMesh->GetAnimInstance();
	if (EquipWeaponMesh->IsVisible())
	{
		if (BulletTraceComponent)
		{
			if (CurrentAmmoCount == 0) {
				GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, FString::Printf(TEXT("No Ammo")));
				return; 
			}
			else
			{
				BulletTraceComponent->PerformBulletTrace();
				AnimArmInstance->Montage_Play(G_ShotMontage);
				AnimGunInstance->Montage_Play(P_ShotMontage);
				CurrentAmmoCount--; 
			}
		}
	}
}

void ASCHCharacter::Reload(const FInputActionValue& Value)
{
	//탄창 없을 떄 
	if (TotalAmmoBox.Num() <= 0)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, FString::Printf(TEXT("Empty AmmoBox")));
	}
	//탄창 있을 떄  
	else 
	{
		//풀 장전 상태 
		if (CurrentAmmoCount == MaxAmmoCount)
		{
			GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, FString::Printf(TEXT("Full Ammo")));
			return;
		}; 

		UAnimInstance* AnimArmInstance = SkeletalComp->GetAnimInstance();
		UAnimInstance* AnimGunInstance = EquipWeaponMesh->GetAnimInstance();
		//권총에 총알이 없을 때 - Reload Empty Montage  
		if (CurrentAmmoCount == 0)
		{
			if (AnimArmInstance && P_ReloadEmptyMontage)
			{
				AnimArmInstance->Montage_Play(P_ReloadEmptyMontage);
			}
			if (AnimGunInstance && G_ReloadEmptyMontage)
			{
				AnimGunInstance->Montage_Play(G_ReloadEmptyMontage);
			}
		}
		//권총에 총알이 있을 때 - Reload Montage  
		else
		{
			if (AnimArmInstance && P_ReloadEmptyMontage)
			{
				AnimArmInstance->Montage_Play(P_ReloadMontage);
			}
			if (AnimGunInstance && G_ReloadEmptyMontage)
			{
				AnimGunInstance->Montage_Play(G_ReloadMontage);
			}
		}

		NeedAmmo = MaxAmmoCount - CurrentAmmoCount;
		int32 AmmoIndex = TotalAmmoBox.Num() - 1;
		if (TotalAmmoBox.Num() == 1)
		{
			if (TotalAmmoBox[0] < NeedAmmo)
			{
				CurrentAmmoCount += TotalAmmoBox[0];
				GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, FString::Printf(TEXT("탄창이 부족합니다. 총알: %d / %d"), MaxAmmoCount, CurrentAmmoCount));
				TotalAmmoBox.RemoveAt(TotalAmmoBox.Num() - 1);
				return; 
			}
			else
			{
				CurrentAmmoCount += NeedAmmo;
				TotalAmmoBox[0] -= NeedAmmo; 
				if (TotalAmmoBox[0] <= 0)
					TotalAmmoBox.RemoveAt(0);
			}
		}
		else
		{
			if (TotalAmmoBox[AmmoIndex] < NeedAmmo)
			{
				CurrentAmmoCount += TotalAmmoBox[AmmoIndex];
				NeedAmmo -= TotalAmmoBox[AmmoIndex];
				TotalAmmoBox.RemoveAt(TotalAmmoBox.Num() - 1);
				CurrentAmmoCount += NeedAmmo;
			}
			else
			{
				CurrentAmmoCount += NeedAmmo;
			}
			TotalAmmoBox[TotalAmmoBox.Num() - 1] -= NeedAmmo;
			if (TotalAmmoBox[TotalAmmoBox.Num() - 1] <= 0)
			{
				TotalAmmoBox.RemoveAt(TotalAmmoBox.Num() - 1);
			}
		}
	}
}

void ASCHCharacter::Zoom(const FInputActionValue& Value)
{
	IsZoom = !IsZoom;
}

//void ASCHCharacter::ZoomEnd(const FInputActionValue& Value)
//{
//	IsZoom = false;
//}

int32 ASCHCharacter::GetAmmoBoxIndex() const 
{
	return TotalAmmoBox.Num(); 
}

void ASCHCharacter::AddHealth(float Amount)
{
	Health = FMath::Clamp(Health + Amount, 0.0f, MaxHealth);
}

void ASCHCharacter::AddStamina(float Amount)
{
	Stamina = FMath::Clamp(Stamina + Amount, 0.0f, MaxStamina);
}

void ASCHCharacter::BeginBlinkSequence()
{
	if (!HandLight || !GetWorld())
	{
		return;
	}

	IsBlinking = true;
	LightOn = false;
	HandLight->SetVisibility(false);

	GetWorld()->GetTimerManager().SetTimer(TimerHandle_Blink, this, &ASCHCharacter::ToggleHandLight, BlinkInterval, true);
	GetWorld()->GetTimerManager().SetTimer(TimerHandle_EndBlink, this, &ASCHCharacter::FinishBlinkSequence, BlinkDuration, false);
}

void ASCHCharacter::ToggleHandLight()
{
	if (!HandLight) return;

	LightOn = !LightOn;
	HandLight->SetVisibility(LightOn);
}

void ASCHCharacter::FinishBlinkSequence()
{
	if (!HandLight || !GetWorld()) return;

	GetWorld()->GetTimerManager().ClearTimer(TimerHandle_Blink);
	GetWorld()->GetTimerManager().ClearTimer(TimerHandle_EndBlink);
	GetWorld()->GetTimerManager().ClearTimer(TimerHandle_Delay);

	IsBlinking = false;

	if (bEndStateOn)
	{
		HandLight->SetVisibility(true);
		LightOn = true;
	}
	else
	{
		HandLight->SetVisibility(false);
		LightOn = false;
	}
}

void ASCHCharacter::ClearBlinkTimers()
{
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle_Delay);
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle_Blink);
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle_EndBlink);
	}
	IsBlinking = false;
}