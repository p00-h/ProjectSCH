#include "Character/SCHCharacter.h"
#include "Controller/SCHPlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "LineTrace/BulletTraceComponent.h"
#include "LineTrace/ItemeTraceComponent.h"
#include "Item/Public/BaseItem.h"
#include "AmmoBoxItem.h"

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
	
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = true;
	bUseControllerRotationRoll = false;

	WalkSpeed = 200.f;
	SprintSpeed = 450.f;
	CrouchSpeed = 130.f;
	ProneSpeed = 100.f;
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

	EquipWeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("EquipWeaponMesh"));
	EquipWeaponMesh->SetupAttachment(SkeletalComp,TEXT("WeaponSocket"));
	EquipWeaponMesh->SetVisibility(false);
	

	BulletTraceComponent = CreateDefaultSubobject<UBulletTraceComponent>(TEXT("BulletTraceComp"));
	ItemeTraceComponent = CreateDefaultSubobject<UItemeTraceComponent>(TEXT("LineTraceComp"));

	NearByItem = nullptr;
	MaxAmmoCount = 7;
	CurrentAmmoCount = 0;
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
		}
	}
}

void ASCHCharacter::Walk(const FInputActionValue& Value)
{
	FVector WalkInput = Value.Get<FVector>();
	if (!FMath::IsNearlyZero(WalkInput.X))
	{
		AddMovementInput(GetActorForwardVector(), WalkInput.X);
	}
	if (!FMath::IsNearlyZero(WalkInput.Y))
	{
		AddMovementInput(GetActorRightVector(), WalkInput.Y);
	}
}

void ASCHCharacter::Look(const FInputActionValue& Value)
{
	FVector2D LookInput = Value.Get<FVector2D>();
	AddControllerYawInput(LookInput.X);
	AddControllerPitchInput(LookInput.Y);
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
}

void ASCHCharacter::CrouchEnd(const FInputActionValue& Value)
{
	if (GetCharacterMovement())
	{
		GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	}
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
	UAnimInstance* AnimInstance = SkeletalComp->GetAnimInstance();
	if (EquipWeaponMesh->IsVisible())
	{
		if (BulletTraceComponent)
		{
			if (CurrentAmmoCount <= 0) {
				GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, FString::Printf(TEXT("No Ammo")));
				return; 
			}
			else
			{
				BulletTraceComponent->PerformBulletTrace();
				AnimInstance->Montage_Play(G_ShotMontage); 
				AnimInstance->Montage_Play(P_ShotMontage);
				CurrentAmmoCount--; 
			}
		}
	}
}
void ASCHCharacter::Reload(const FInputActionValue& Value)
{
	GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, FString::Printf(TEXT("ReLoad Function")));

	UAnimInstance* AnimArmInstance = SkeletalComp->GetAnimInstance();
	UAnimInstance* AnimGunInstance = EquipWeaponMesh->GetAnimInstance(); 

	//탄창 X  
	if (TotalAmmoBox.Num() == 0)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, FString::Printf(TEXT("Empty AmmoBox")));
		AnimArmInstance->Montage_Play(P_ReloadEmptyMontage);
		AnimGunInstance->Montage_Play(G_ReloadEmptyMontage);
		return; 
	}
	else //탄창 >= 1 
	{
		for (int i = 0; i < MaxAmmoCount; ++i)
		{
			if (CurrentAmmoCount >= MaxAmmoCount)
			{
				GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, FString::Printf(TEXT("Full Ammo")));

				return;
			}
			CurrentAmmoCount++;

		}
	}
	AnimArmInstance->Montage_Play(P_ReloadMontage);
	AnimGunInstance->Montage_Play(G_ReloadMontage);
	//장전 중에 이동 또는 사격 멈추기 - 추후 구현 
	//Reloading 구현 
}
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