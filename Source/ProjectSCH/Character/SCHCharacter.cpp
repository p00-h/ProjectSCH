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
#include "Blueprint/UserWidget.h"
#include "Inventory/InventoryComponent.h"
#include "AI/BossDemoCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "Public/FireModes.h"
#include "Item/Public/PotionItem.h"
#include "Item/Public/PickupWeapon.h"
#include "PaperInteraction_Item.h"
#include "Components/PointLightComponent.h"
#include "Components/AudioComponent.h"
#include "AI/BossDemoCharacter.h"
#include "AI/Boss.h"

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
	
	PistolLightMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PistolLight"));
	PistolLightMesh->SetupAttachment(EquipWeaponMesh);

	FireFlash = CreateDefaultSubobject<UPointLightComponent>(TEXT("FireFlash"));
	FireFlash->SetupAttachment(EquipWeaponMesh);
	FireFlash->SetVisibility(false);

	HandLight = CreateDefaultSubobject<USpotLightComponent>(TEXT("HandLight"));
	HandLight->SetupAttachment(EquipWeaponMesh, TEXT("PistolLight"));

	MAG = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MAG"));
	MAG->SetupAttachment(EquipWeaponMesh, TEXT("MAG"));

	MAG_C = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MAG_C"));
	MAG_C->SetupAttachment(EquipWeaponMesh, TEXT("MAG_C"));

	//SkeletalMesh & EquipWeapon bool 속성 관리 
	SetHidePlayerAndWeqponComp(false);

	LowHeartAudioComp = CreateDefaultSubobject<UAudioComponent>(TEXT("LowHeartAudioComp"));
	LowHeartAudioComp->SetupAttachment(RootComponent);
	LowHeartAudioComp->bAutoActivate = false;

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = true;
	bUseControllerRotationRoll = false;

	DelayBeforeBlink = 0.5f;
	BlinkDuration = 2.f;
	BlinkInterval = 0.1f;

	BulletTraceComponent = CreateDefaultSubobject<UBulletTraceComponent>(TEXT("BulletTraceComp"));
	ItemeTraceComponent = CreateDefaultSubobject<UItemeTraceComponent>(TEXT("LineTraceComp"));
	InventoryComponent = CreateDefaultSubobject<UInventoryComponent>(TEXT("InventoryComp"));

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

	MaxHealth = 100.0f;
	Health = MaxHealth;
	MaxStamina = 100.0f;
	Stamina = MaxStamina;
	AttackDamage = 30.0f;

	NearByItem = nullptr;
	MaxAmmoCount = 7;
	CurrentAmmoCount = 0;

	//Zoom
	DefaultFOV = 90.f; // 기본시야
	ZoomFOV = 50.f;  // 줌 시야
	ZoomSpeed = 20.f; // 전환 속도
	IsZoom = false; // 줌 상태

	//Mouse
	MaxPitch = 60.f;
	LowPitch = -60.f;

	bWalk = false;
	bSprint = false; 
	WalkStaminaRate = 0.2f;
	SprintStaminaRate = 0.8f; 

	KickPitch = 1.2f; 
	KickYaw = FMath::RandRange(-0.3f, 0.3f);
	BaseInterpSpeed = 6.0f; 
	RecoilPitch = 0.f;
	RecoilYaw = 0.f;
	OldPitch = 0.f;
	OldYaw = 0.f; 

	FireMode = EFireMode::Single;
	SingleFireRPM = 100.0f;
	AutoFireRPM = 600.0f; 
	LastFireTime = -1.0f; 
}

void ASCHCharacter::BeginPlay()
{
	Super::BeginPlay();
	FireFlash->SetVisibility(false);

	ASCHPlayerController* PC = Cast<ASCHPlayerController>(GetController());
	if (PC && PC->PlayerCameraManager)
	{
		PC->PlayerCameraManager->SetFOV(65.f);
	}
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	GetCapsuleComponent()->SetCollisionResponseToChannel(
		//Collision Profile -> Item Channel에 대해 Overlap  
		ECC_GameTraceChannel2,
		ECollisionResponse::ECR_Overlap
	);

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

	InteractionWidget = CreateWidget<UUserWidget>(GetWorld(), InteractionActor);
	if (InteractionWidget)
	{
		InteractionWidget->AddToViewport();
		InteractionWidget->SetVisibility(ESlateVisibility::Hidden);
	}
	if (USCHGameInstance* GI = GetGameInstance<USCHGameInstance>())
	{
		if (GI->bHasSaved)
		{
			GI->LoadIntoCharacter(this);
		}
	}

	if (MainHUDWidgetClass)
	{
		if (ASCHPlayerController* PlayerController = Cast<ASCHPlayerController>(GetController()))
		{
			MainHUDWidget = CreateWidget<UUserWidget>(PlayerController, MainHUDWidgetClass);
			MainHUDWidget->AddToViewport();
		}
	}

	if (LowHeartSound)
	{
		LowHeartAudioComp = UGameplayStatics::SpawnSoundAttached(
			LowHeartSound,
			GetRootComponent(),
			NAME_None,
			FVector::ZeroVector,
			EAttachLocation::KeepRelativeOffset,
			true
		);

		LowHeartAudioComp->Stop();
	}

	if (HandLight)
	{
		HandLight->SetLightColor(FLinearColor(0.7f, 0.8f, 1.0f));
		HandLight->SetIntensity(80.f);
		HandLight->SetInnerConeAngle(20.f);
		HandLight->SetOuterConeAngle(35.f);
		HandLight->SetAttenuationRadius(700.f);

		HandLight->SetVolumetricScatteringIntensity(0.0f);
		HandLight->bUseInverseSquaredFalloff = false;
		HandLight->bAffectsWorld = true;
		HandLight->SetCastShadows(true);

		HandLight->SetVisibility(false);
	}

	if (EquipWeaponMesh && HandLight)
	{
		bool bWeaponVisible = EquipWeaponMesh->IsVisible();
		HandLight->SetVisibility(bWeaponVisible);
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
	Camera->SetFieldOfView(NewFOV);

	if (!InteractionWidget) return; 
	AActor* HitActor = ItemeTraceComponent->PerformLineTrace(false); 
	ABaseItem* LookItem = Cast<ABaseItem>(HitActor);
	bool bCanPickUp = (NearByItem && NearByItem == LookItem);
	InteractionWidget->SetVisibility(bCanPickUp ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	
	if (LookItem != NearByItem)
	{
		LookItem->SetOutLine(false);
	}
	else
	{
		LookItem->SetOutLine(true);
	}

	bool IsMoving = (GetCharacterMovement() && GetCharacterMovement()->GetCurrentAcceleration().SizeSquared() > 1.f);
	const float Rate = bSprint ? SprintStaminaRate : WalkStaminaRate; 
	const float signRate = (IsMoving ? -Rate : Rate) * DeltaTime; 
	Stamina = FMath::Clamp(Stamina + signRate, 0.f, MaxStamina);
	if (Stamina <= 0.f && bSprint)
	{
		bSprint = false; 
		if (GetCharacterMovement())
		{
			GetCharacterMovement()->MaxWalkSpeed = WalkSpeed; 
		}
	}
	//View Punch 감쇠 로직 
	ASCHPlayerController* PC = Cast<ASCHPlayerController>(GetController());
	if (IsZoom)
		PC->PlayerCameraManager->SetFOV(60.f);
	else
	{
		PC->PlayerCameraManager->SetFOV(72.f);
	}
	if (!PC) return; 

	OldPitch = RecoilPitch;
	OldYaw = RecoilYaw; 
	float RecoilMul = GetRecoilMulByState(); 
	InterpSpeed = BaseInterpSpeed * RecoilMul;
	RecoilPitch = FMath::FInterpTo(RecoilPitch, 0.f, DeltaTime, InterpSpeed);
	RecoilYaw = FMath::FInterpTo(RecoilYaw, 0.f, DeltaTime, InterpSpeed);
	
	if (!FMath::IsNearlyZero(RecoilPitch - OldPitch))
	{
		PC->AddPitchInput(RecoilPitch - OldPitch);
	}
	if (!FMath::IsNearlyZero(RecoilYaw - OldYaw))
	{
		PC->AddYawInput(RecoilYaw - OldYaw);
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
				EnhancedInput->BindAction(PlayerController->FireAction, ETriggerEvent::Started, this, &ASCHCharacter::FireStart);
				EnhancedInput->BindAction(PlayerController->FireAction, ETriggerEvent::Completed, this, &ASCHCharacter::FireStop);
				EnhancedInput->BindAction(PlayerController->FireAction, ETriggerEvent::Canceled, this, &ASCHCharacter::FireStop);
			}
			if (PlayerController->ToggleFireAction)
			{
				EnhancedInput->BindAction(PlayerController->ToggleFireAction, ETriggerEvent::Started, this, &ASCHCharacter::ToggleFire);
			}
			if (PlayerController->ReloadAction)
			{
				EnhancedInput->BindAction(PlayerController->ReloadAction, ETriggerEvent::Started, this, &ASCHCharacter::Reload);
			}

			if (PlayerController->ZoomAction)
			{
				EnhancedInput->BindAction(PlayerController->ZoomAction, ETriggerEvent::Started, this, &ASCHCharacter::Zoom);
			}
			if (PlayerController->InventoryAction)
			{
				EnhancedInput->BindAction(PlayerController->InventoryAction, ETriggerEvent::Started, this, &ASCHCharacter::ToggleInventory);
			}
			if (PlayerController->LowerAction)
			{
				EnhancedInput->BindAction(PlayerController->LowerAction, ETriggerEvent::Started, this, &ASCHCharacter::LowerPistol);
			}
			if (PlayerController->ItemInterAction)
			{
				EnhancedInput->BindAction(PlayerController->ItemInterAction, ETriggerEvent::Started, this, &ASCHCharacter::Interaction);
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

	float CurrentMouseSpeed = IsZoom ? MouseSpeed * 0.3f : MouseSpeed;
	AddControllerYawInput(LookInput.X * GetWorld()->DeltaTimeSeconds * CurrentMouseSpeed);
	AddControllerPitchInput(LookInput.Y * GetWorld()->DeltaTimeSeconds * CurrentMouseSpeed);

	if (Controller)
	{
		FRotator ControlRot = Controller->GetControlRotation();
		ControlRot.Pitch = FMath::ClampAngle(ControlRot.Pitch, LowPitch, MaxPitch);
		Controller->SetControlRotation(ControlRot);
	}
}

void ASCHCharacter::SprintStart(const FInputActionValue& Value)
{
	if (Stamina > 0.0f) bSprint = true; 

	if (!bWalk)
	{
		if (bSprint)
		{
			if (GetCharacterMovement())
			{
				GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
			}
			Stamina = FMath::Clamp(Stamina - SprintStaminaRate, 0.0f, MaxStamina);
		}
		else
		{
			Stamina = FMath::Clamp(Stamina + SprintStaminaRate, 0.0f, MaxStamina);
		}
		GEngine->AddOnScreenDebugMessage(-1, 1.f, FColor::Red, FString::Printf(TEXT("[Sprint]Stamina: %f"), GetStamina()));
	}
}

void ASCHCharacter::SprintEnd(const FInputActionValue& Value)
{
	bSprint = false; 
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
	UE_LOG(LogTemp, Warning, TEXT("전체총알: %d"), GetTotalAmmoCount());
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
	if (!IsValid(NearByItem)) return;
	//Overlap Event 발생 && ItemLineTrace 충돌했을 때 
	AActor* HitActor = ItemeTraceComponent->PerformLineTrace(true);
	ABaseItem* LookItem = Cast<ABaseItem>(HitActor);

	if (!IsValid(NearByItem) || LookItem != NearByItem) return; 
	if (ItemPickupSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, ItemPickupSound, GetActorLocation());
	}
	//아이템 -> 인벤토리 
	if (InventoryComponent)
	{
		InventoryComponent->AddItem(LookItem->GetItemID());

		InventoryComponent->OnInventoryUpdated.Broadcast(); 
	}
	NearByItem->OnPickup(this);

	//위젯 끄기 
	if (InteractionWidget)
	{
		InteractionWidget->SetVisibility(ESlateVisibility::Hidden);
	}
	NearByItem = nullptr;
}

void ASCHCharacter::FireStart(const FInputActionValue& Value)
{
	if (!EquipWeaponMesh || !EquipWeaponMesh->IsVisible()) return; 
	if (CurrentAmmoCount <= 0) return; 
	if (bUIOpen) return; 
	//월드가 시작되고 현재 걸린 시간(초)를 저장 
	const float NowTime = GetWorld()->GetTimeSeconds(); 
	//1발 쏘고 다음 행동까지의 시간 간격(초) 
	//계산 하기 전 1.0f < RMP < RPM을 보장 < 안정성  
	if (FireMode == EFireMode::Single)
	{
		//100RPM => 발사 간격 = 0.6초 
		const float interval = 60.0f / FMath::Max(1.0f, SingleFireRPM);
		if (NowTime - LastFireTime >= interval)
		{
			OnFireStarted.Broadcast();
			Fire();
			LastFireTime = NowTime;
		}
	}
	else
	{
		//600RPM => 발사 간격 = 0.1초   
		const float interval = 60.f / FMath::Max(1.0f, AutoFireRPM);
		if (!GetWorldTimerManager().IsTimerActive(AutoFireTimer))
		{
			OnFireStarted.Broadcast();
			Fire();
			GetWorldTimerManager().SetTimer(AutoFireTimer, this, &ASCHCharacter::Fire, interval, true);
		}
	}
}
void ASCHCharacter::FireStop(const FInputActionValue& Value)
{
	GetWorldTimerManager().ClearTimer(AutoFireTimer);
	OnFireStopped.Broadcast();
}
void ASCHCharacter::Fire()
{
	ASCHPlayerController* PC = Cast<ASCHPlayerController>(GetController());
	if (!PC) return; 

	UAnimInstance* AnimArmInstance = SkeletalComp->GetAnimInstance();
	UAnimInstance* AnimGunInstance = EquipWeaponMesh->GetAnimInstance();

	const float RecoilMult = GetRecoilMulByState();  

	if (EquipWeaponMesh->IsVisible())
	{
		if (BulletTraceComponent)
		{
			if (CurrentAmmoCount == 0) {
				GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, FString::Printf(TEXT("No Ammo")));
				GetWorldTimerManager().ClearTimer(AutoFireTimer);
				OnFireStopped.Broadcast();
				return;
			}
			else
			{
				RecoilPitch += KickPitch * RecoilMult;
				RecoilYaw += KickYaw * RecoilMult;
				if (GetCharacterMovement()->MaxWalkSpeed <= WalkSpeed)
				{
					PC->AddPitchInput(KickPitch * RecoilMult);
					PC->AddYawInput(KickYaw * RecoilMult);
					AnimArmInstance->Montage_Play(G_ShotMontage);
					AnimGunInstance->Montage_Play(P_ShotMontage);

					if (FireFlash)
					{
						FireFlash->SetVisibility(true);

						GetWorldTimerManager().SetTimer(
							MuzzleLightTimer,
							[this]() { FireFlash->SetVisibility(false); },
							0.03f,
							false
						);
					}
					OnTakeDamage();
					CurrentAmmoCount--;
					OnAmmoChanged.Broadcast(CurrentAmmoCount);
				}
			}
		}
	}
}
void ASCHCharacter::ToggleFire(const FInputActionValue& Value)
{
	if (!EquipWeaponMesh || !EquipWeaponMesh->IsVisible()) return; 

	FireMode = (FireMode == EFireMode::Single) ? EFireMode::Auto : EFireMode::Single;

	GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::White, FString::Printf(TEXT("FireMode: %s"), 
		FireMode == EFireMode::Single ? TEXT("Single") : TEXT("Auto")));
}

void ASCHCharacter::Reload(const FInputActionValue& Value)
{
	//탄창 없을 떄 
	if (TotalAmmoBox.Num() <= 0)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, FString::Printf(TEXT("Empty AmmoBox")));
		for (auto& n : InventoryComponent->Items)
		{
			if (n.ItemID == "AmmoBox")
				n.ItemID = NAME_None;
			InventoryComponent->OnInventoryUpdated.Broadcast();
		}
	}
	//탄창 있을 떄  
	else
	{
		for (auto& n : InventoryComponent->Items)
		{
			if (n.ItemID == "AmmoBox")
				n.ItemCount = TotalAmmoBox.Num();
			InventoryComponent->OnInventoryUpdated.Broadcast();
		}
		IsZoom = false;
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

void ASCHCharacter::ToggleInventory(const FInputActionValue& Value)
{
	if (MainHUDWidget)
	{
		FName const FunctionName = TEXT("ToggleInventoryWindow");

		if (UFunction* Function = MainHUDWidget->FindFunction(FunctionName))
		{
			MainHUDWidget->ProcessEvent(Function, nullptr);
		}
	}
}
void ASCHCharacter::LowerPistol(const FInputActionValue& Value)
{
	if(UAnimInstance* P_AnimInstance = SkeletalComp->GetAnimInstance())
	{
		P_AnimInstance->Montage_Stop(0.05f);
		P_AnimInstance->Montage_Play(P_LowerMontage,1.f);
	}
	if (SkeletalComp->IsVisible() && EquipWeaponMesh->IsVisible())
	{
		SetHidePlayerAndWeqponComp(false);
	}
	auto& inv = InventoryComponent->Items;
	for (int32 i = 0; i < InventoryComponent->Items.Num(); ++i)
	{
		if (inv[i].ItemID == NAME_None)
		{
			inv[i].ItemID = FName("Pistol");
			inv[i].ItemCount++;
			return; 
		}
		if (inv[i].ItemID == FName("Pistol"))
		{
			inv[i].ItemCount++;
			return; 
		}
	}
	GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, FString::Printf(TEXT("Full Space")));
}
void ASCHCharacter::Interaction(const FInputActionValue& Value)
{
	ASCHPlayerController* PC = Cast<ASCHPlayerController>(GetController());

	FHitResult Hit; 
	const FRotator CameraRotation = PC->PlayerCameraManager->GetCameraRotation();
	const FVector Start = PC->PlayerCameraManager->GetCameraLocation(); 
	const FVector End = Start + (CameraRotation.Vector() * 300.f); 
	FCollisionQueryParams Parms; 
	Parms.AddIgnoredActor(this);

	if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Parms))
	{
		if (APaperInteraction_Item* Paper = Cast<APaperInteraction_Item>(Hit.GetActor()))
		{
			if (PC)
			{
				Paper->Toggle(PC);
			}
		}
	}
}
//Ammo Getter() 
int32 ASCHCharacter::GetCurrAmmo() const //현재 총알 
{
	return CurrentAmmoCount;
}
int32 ASCHCharacter::GetMaxAmmo() const //최대 총알 
{
	return MaxAmmoCount;
}
int32 ASCHCharacter::GetAmmoBoxIndex() const //탄창 수 
{
	return TotalAmmoBox.Num();
}
int32 ASCHCharacter::GetTotalAmmoCount() const
{
	int32 Sum = 0;
	for (int32 i : TotalAmmoBox)
	{
		Sum += i; 
	}
	return Sum; 
}
bool ASCHCharacter::GetIsEquipWeapon() const
{
	const bool bArm = SkeletalComp && SkeletalComp->GetVisibleFlag(); 
	const bool bWea = EquipWeaponMesh && EquipWeaponMesh->GetVisibleFlag();
	return bArm && bWea; 
}

//Health & Stamina Getter() 
float ASCHCharacter::GetHealth() const
{
	return Health; 
}
float ASCHCharacter::GetStamina() const
{
	return Stamina; 
}
float ASCHCharacter::GetMaxHealth() const
{
	return MaxHealth; 
}
float ASCHCharacter::GetMaxStamina() const
{
	return MaxStamina;
}

void ASCHCharacter::PlayHeartSound()
{
	if (LowHeartAudioComp && !LowHeartAudioComp->IsPlaying())
	{
		LowHeartAudioComp->Play();
	}
}

void ASCHCharacter::StopHeartSound()
{
	if (LowHeartAudioComp && LowHeartAudioComp->IsPlaying())
	{
		LowHeartAudioComp->Stop();
	}
}

TArray<FInventorySlot> ASCHCharacter::GetInventorySnapshot()
{
	if (UInventoryComponent* Inv = FindComponentByClass<UInventoryComponent>())
	{
		return Inv->GetSnapshot(); 
	}
	return {};
}

float ASCHCharacter::GetRecoilMulByState() const
{
	float RecoilMul = 1.f;
	//(속도 Vector)^2 = 크기 
	const bool IsMoving = GetVelocity().SizeSquared() > 100.0f;

	if (IsZoom) RecoilMul *= 0.8f;
	else RecoilMul *= 1.0f;

	if (IsMoving) RecoilMul *= IsZoom ? 1.1f : 1.3f;
	
	if (bIsCrouched) RecoilMul *= 0.9f;

	if (FireMode == EFireMode::Auto) RecoilMul *= 1.2f;

	return RecoilMul;
}
float ASCHCharacter::GetSpreadMulByState() const
{
	float SpreadMul = 1.f;
	const bool IsMoving = GetVelocity().SizeSquared() > 100.0f;

	if (IsZoom)
		SpreadMul *= 0.55f;
	else
		SpreadMul *= 1.0f;

	if (IsMoving)
		SpreadMul *= IsZoom ? 1.1f : 1.3f;
	
	if (bIsCrouched)
		SpreadMul *= 0.85f;

	if (FireMode == EFireMode::Auto)
		SpreadMul *= 1.2f;

	return SpreadMul;
}
UInventoryComponent* ASCHCharacter::GetInventory() const
{
	return InventoryComponent;
}
//Level 전환 시 복원하기 위해 체력/스테미나/현재 총알 저장 
float ASCHCharacter::SetHealth(float Amount)
{
	Health = FMath::Clamp(Amount, 0.0f, MaxHealth);
	return Health;
}
float ASCHCharacter::SetStamina(float Amount)
{
	Stamina = FMath::Clamp(Amount, 0.0f, MaxStamina);
	return Stamina;
}
void ASCHCharacter::SetCurrAmmo(int32 Ammo)
{
	CurrentAmmoCount = Ammo; 
}

void ASCHCharacter::SetHidePlayerAndWeqponComp(bool bEnabled)
{
	SkeletalComp->SetCastShadow(bEnabled); // 그림자
	SkeletalComp->SetVisibility(bEnabled);

	EquipWeaponMesh->SetCastShadow(bEnabled);// 그림자
	EquipWeaponMesh->SetVisibility(bEnabled);

	PistolLightMesh->SetVisibility(bEnabled);
	PistolLightMesh->SetCastShadow(bEnabled); // 그림자

	HandLight->SetVisibility(bEnabled);
	
	MAG->SetVisibility(bEnabled);
	MAG->SetCastShadow(bEnabled); // 그림자

	MAG_C->SetVisibility(bEnabled);
	MAG_C->SetCastShadow(bEnabled); // 그림자

	FireFlash->SetVisibility(bEnabled);
}

void ASCHCharacter::Zoom(const FInputActionValue& Value)
{
	if (!EquipWeaponMesh || !EquipWeaponMesh->IsVisible())
	{
		return;
	}

	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;

	if(GetCharacterMovement()->MaxWalkSpeed <= WalkSpeed)
	{
		IsZoom = !IsZoom;
	}
}

void ASCHCharacter::AddHealth(float Amount)
{
	float CurrentHealth = Health; 
	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Current Health: %f"), CurrentHealth));
	Health = FMath::Clamp(Health + Amount, 0.0f, MaxHealth);
	OnHealthChanged.Broadcast(Health);
	OnHealthChangedEvent(Health);
}

void ASCHCharacter::AddStamina(float Amount)
{
	float CurrentStamina = Health;
	Stamina = FMath::Clamp(Stamina + Amount, 0.0f, MaxStamina);
	GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Blue, FString::Printf(TEXT("Player Stamina: %f -> %f"), CurrentStamina, GetStamina()));
}

// 데미지 피격 함수 [ 2025-10-30 : 강태웅]
float ASCHCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,AController* EventInstigator, AActor* DamageCauser)
{
	Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	if (bUIOpen && !InventoryLocked) return 0.0f; 
	// 체력 감소
	Health -= DamageAmount;
	Health = FMath::Clamp(Health, 0.0f, MaxHealth);

	if (Health <= MaxHealth * 0.3f)
	{
		PlayHeartSound();
	}
	else
	{
		StopHeartSound();
	}

	OnHealthChanged.Broadcast(Health);
	OnHealthChangedEvent(Health);

	UE_LOG(LogTemp, Warning, TEXT("[SCHCharacter] Took Damage: %.1f → Current HP: %.1f"), DamageAmount, Health);
	
	// 체력이 0 이하라면 사망 처리
	if (Health <= 0.0f)
	{
		UE_LOG(LogTemp, Error, TEXT("[SCHCharacter] Player Died!"));
		// 사망 로직 추후 추가 요망
	}

	return DamageAmount;
}

//ApplyPointDamage 호출 -> FPointDamageEvent생성 -> TakeDamage()호출 + 인자 전달 
void ASCHCharacter::OnTakeDamage()
{
	//트레이스 발사 방향 벡터 
	FVector shotDir;
	//트레이스 히트 결과 
	FHitResult shotHit;
	float Atk = AttackDamage;
	AActor* HitActor = BulletTraceComponent->PerformBulletTrace(true, shotHit, shotDir);
	ABossDemoCharacter* Boss = Cast<ABossDemoCharacter>(HitActor);

	if (!shotHit.GetActor()) return; 

	if (HitActor->IsA<ACharacter>())
	{
		if (HitBloodFX)
		{
			UNiagaraFunctionLibrary::SpawnSystemAtLocation(
				GetWorld(),
				HitBloodFX,
				shotHit.ImpactPoint, // 총알이 맞은 위치
				shotHit.ImpactNormal.Rotation() // 표면 방향
			);
		}
	}

	if (HitActor && HitActor->ActorHasTag("Boss"))
	{
		APlayerController* PlayerController = Cast<APlayerController>(GetController());
		AController* InstigatorPC = PlayerController;
		AActor* Causer = this; 
 
		UGameplayStatics::ApplyPointDamage( 
			HitActor,  //대상(보스)
			Atk,       //캐릭터->AIBoss 입힐 데미지 
			shotDir,   
			shotHit,   
			InstigatorPC,//쏜 컨트룰러 
			Causer,      
			UDamageType::StaticClass()
		);
	}
}

int32 ASCHCharacter::Score()
{
	int32 BossScore = 0;
	int32 DemoScore = 0;

	ABoss* Boss = Cast<ABoss>(UGameplayStatics::GetActorOfClass(GetWorld(), ABoss::StaticClass()));
	ABossDemoCharacter* Demo = Cast<ABossDemoCharacter>(UGameplayStatics::GetActorOfClass(GetWorld(), ABossDemoCharacter::StaticClass()));

	if(Boss)
	{
		BossScore = Boss->BossDeathCount;
	}

	if(Demo)
	{
		DemoScore = Demo->DemoDeathCount;
	}

	HighScore = BossScore * 200 + DemoScore * 30;
	return HighScore;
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
USkeletalMesh* ASCHCharacter::GetEquippedWeaponMesh() const
{
#if ENGINE_MAJOR_VERSION >=5
	return EquipWeaponMesh ? Cast<USkeletalMesh>(EquipWeaponMesh->GetSkeletalMeshAsset()) : nullptr;
#else
	return EquipWeaponMesh ? EquipWeaponMesh->GetSkeletalMesh() : nullptr;
#endif
}
