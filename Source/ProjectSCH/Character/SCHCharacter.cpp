#include "Character/SCHCharacter.h"
#include "Controller/SCHPlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputComponent.h"
#include "Item/Public/HealingItem.h"
#include "Item/Public/StaminaItem.h"



ASCHCharacter::ASCHCharacter()
{

	PrimaryActorTick.bCanEverTick = false;
	
	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComp"));
	CapsuleComp->SetupAttachment(RootComponent);

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(CapsuleComp);
	bUseControllerRotationPitch = true;
	bUseControllerRotationYaw = true;
	bUseControllerRotationRoll = false;



	WalkSpeed = 250.f;
	SprintSpeed = 470.f;
	CrouchSpeed = 160.f;
	ProneSpeed = 130.f;

}

void ASCHCharacter::BeginPlay()
{
	Super::BeginPlay();
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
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

void ASCHCharacter::AddHealth(float Amount)
{
	Health = FMath::Clamp(Health + Amount, 0.0f, MaxHealth);
}
void ASCHCharacter::AddStamina(float Amount)
{
	Stamina = FMath::Clamp(Stamina + Amount, 0.0f, MaxStamina);
}

