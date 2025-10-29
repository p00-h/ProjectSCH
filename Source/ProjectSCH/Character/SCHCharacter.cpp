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
#include "Item/Public/AmmoBoxItem.h"
#include "Blueprint/UserWidget.h"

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

	EquipWeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("EquipWeaponMesh"));
	EquipWeaponMesh->SetupAttachment(SkeletalComp,TEXT("WeaponSocket"));
	EquipWeaponMesh->SetVisibility(false);
	
	BulletTraceComponent = CreateDefaultSubobject<UBulletTraceComponent>(TEXT("BulletTraceComp"));
	ItemeTraceComponent = CreateDefaultSubobject<UItemeTraceComponent>(TEXT("LineTraceComp"));

	WalkSpeed = 250.f;
	SprintSpeed = 470.f;
	CrouchSpeed = 160.f;
	ProneSpeed = 130.f;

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

	InteractionWidget = CreateWidget<UUserWidget>(GetWorld(), InteractionActor);
	if (InteractionWidget)
	{
		InteractionWidget->AddToViewport();
		InteractionWidget->SetVisibility(ESlateVisibility::Hidden);
	}
}
void ASCHCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (!InteractionWidget) return; 

	AActor* HitActor = ItemeTraceComponent->PerformLineTrace(false);
	ABaseItem* LookItem = Cast<ABaseItem>(HitActor);
	bool bCanPickUP = (NearByItem == LookItem && NearByItem);
	if (bCanPickUP)
	{
		InteractionWidget->SetVisibility(ESlateVisibility::Visible);
	}
	else
	{
		InteractionWidget->SetVisibility(ESlateVisibility::Hidden);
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
	AActor* HitActor = ItemeTraceComponent->PerformLineTrace(true); 
	ABaseItem* LookItem = Cast<ABaseItem>(HitActor);
	
	if (NearByItem == LookItem)
	{
		NearByItem->OnPickup(this);
		//위젯 끄기 
		if (InteractionWidget)
		{
			InteractionWidget->SetVisibility(ESlateVisibility::Hidden);
		}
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