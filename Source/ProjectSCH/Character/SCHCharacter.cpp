#include "Character/SCHCharacter.h"
#include "Controller/SCHPlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/SpotLightComponent.h"
#include "TimerManager.h"
#include "EnhancedInputComponent.h"

ASCHCharacter::ASCHCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	//CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComp"));
	//CapsuleComp->SetupAttachment(RootComponent);

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	//SpringArm->SetupAttachment(CapsuleComp);
	SpringArm->SetupAttachment(GetCapsuleComponent());
	SpringArm->bUsePawnControlRotation = true;
	SpringArm->bDoCollisionTest = false;
	SpringArm->ProbeSize = 12.0f; // 충돌 감지 구체 크기
	SpringArm->ProbeChannel = ECC_Camera; // 카메라 충돌용 채널

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);
			
	SkeletalComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalComp"));
	SkeletalComp->SetupAttachment(Camera);

	HandLight = CreateDefaultSubobject<USpotLightComponent>(TEXT("HandLight"));
	HandLight->SetupAttachment(SkeletalComp);
	HandLight->SetVisibility(true);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = true;
	bUseControllerRotationRoll = false;

	WalkSpeed = 300.f;
	SprintSpeed = 450.f;
	CrouchSpeed = 160.f;
	ProneSpeed = 130.f;
	CrouchEyeOffset = FVector(0.f);
	MouseSpeed = 20.f;

	DelayBeforeBlink = 0.5f;
	BlinkDuration = 2.f;
	BlinkInterval = 0.1f;
	bEndStateOn = true;
	IsBlinking = false;
	LightOn = false;
	CrouchedHalfHeight = 40.f;
	
	// 앉기 관련 변수 초기화
	DefaultHalfHeight = 96.f;
	CrouchedHalfHeight = 40.f;
	CapsuleInterpSpeed = 10.f;
	TargetHalfHeight = 0.f;
	bIsCrouchingSmooth = false;

}

void ASCHCharacter::BeginPlay()
{
	Super::BeginPlay();
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;

	UCharacterMovementComponent* MoveComp = GetCharacterMovement();
	if (MoveComp)
	{
		MoveComp->BrakingDecelerationWalking = 800.f;
		MoveComp->BrakingFrictionFactor = 0.8f;
		MoveComp->GroundFriction = 5.0f;
		MoveComp->MaxAcceleration = 800.f;
	}

	if (HandLight)
	{
		HandLight->SetVisibility(true);
		LightOn = false;
	}

	UCapsuleComponent* Capsule = GetCapsuleComponent();
	if (Capsule)
	{
		DefaultHalfHeight = Capsule->GetUnscaledCapsuleHalfHeight();
		CurrentHalfHeight = DefaultHalfHeight;
		TargetHalfHeight = DefaultHalfHeight;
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

			if (PlayerController->ReloadAction)
			{
				EnhancedInput->BindAction(PlayerController->ReloadAction, ETriggerEvent::Triggered, this, &ASCHCharacter::Reload);
			}

			if (PlayerController->ZoomAction)
			{
				EnhancedInput->BindAction(PlayerController->ZoomAction, ETriggerEvent::Started, this, &ASCHCharacter::ZoomStart);
				EnhancedInput->BindAction(PlayerController->ZoomAction, ETriggerEvent::Completed, this, &ASCHCharacter::ZoomEnd);
			}

			if (PlayerController->FireAction)
			{
				EnhancedInput->BindAction(PlayerController->FireAction, ETriggerEvent::Triggered, this, &ASCHCharacter::Fire);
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

void ASCHCharacter::Reload(const FInputActionValue& Value)
{
}

void ASCHCharacter::ZoomStart(const FInputActionValue& Value)
{
}

void ASCHCharacter::ZoomEnd(const FInputActionValue& Value)
{
}

void ASCHCharacter::Fire(const FInputActionValue& Value)
{
}

void ASCHCharacter::PickUpPistol()
{
	if (IsBlinking || LightOn)
	{
		return;
	}

	ClearBlinkTimers();

	if (GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(TimerHandle_Delay, this, &ASCHCharacter::BeginBlinkSequence, DelayBeforeBlink, false);
	}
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

	UE_LOG(LogTemp, Verbose, TEXT("HandLight Toggle: %s"), LightOn ? TEXT("On") : TEXT("Off"));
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

	UE_LOG(LogTemp, Log, TEXT("HandLight finished blinking. Final state: %s"), LightOn ? TEXT("On") : TEXT("Off"));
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

