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
	SkeletalComp->SetCastShadow(false);

	EquipWeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("EquipWeaponMesh"));
	EquipWeaponMesh->SetupAttachment(SkeletalComp, TEXT("WeaponSocket"));
	EquipWeaponMesh->SetCastShadow(false);
	
	PistolLightMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PistolLight"));
	PistolLightMesh->SetupAttachment(EquipWeaponMesh);
	PistolLightMesh->SetCastShadow(false);

	FireFlash = CreateDefaultSubobject<UPointLightComponent>(TEXT("FireFlash"));
	FireFlash->SetupAttachment(EquipWeaponMesh);
	FireFlash->SetVisibility(false);

	HandLight = CreateDefaultSubobject<USpotLightComponent>(TEXT("HandLight"));
	HandLight->SetupAttachment(EquipWeaponMesh, TEXT("PistolLight"));
	HandLight->SetVisibility(false);

	MAG = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MAG"));
	MAG->SetupAttachment(EquipWeaponMesh, TEXT("MAG"));
	MAG->SetCastShadow(false);

	MAG_C = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MAG_C"));
	MAG_C->SetupAttachment(EquipWeaponMesh, TEXT("MAG_C"));
	MAG_C->SetCastShadow(false);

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

	AttackDamage = 30.0f;

	NearByItem = nullptr;
	MaxAmmoCount = 7;
	CurrentAmmoCount = 0;

	//Zoomw
	DefaultFOV = 90.f; // 기본시야
	ZoomFOV = 30.f;  // 줌 시야
	ZoomSpeed = 20.f; // 전환 속도
	IsZoom = false; // 줌 상태

	ZoomMoveScale = 0.5f; //줌 On - 캐릭터 이속 감소 
	ZoomAcceleration = 0.7f; //줌 On - 캐릭터 가속 감소 - 무겁게 

	//Mouse
	MaxPitch = 60.f;
	LowPitch = -60.f;

	bWalk = false;
	bSprint = false; 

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

	BossScore = 0;
	DemoScore = 0;
}

void ASCHCharacter::BeginPlay()
{
	Super::BeginPlay();
	FireFlash->SetVisibility(false);

	ASCHPlayerController* PC = Cast<ASCHPlayerController>(GetController());

	/*if (PC && PC->PlayerCameraManager)
	{
		PC->PlayerCameraManager->SetFOV(65.f);
	}*/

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
		HandLight->SetLightColor(FLinearColor(0.95f, 0.9f, 0.8f));
		HandLight->SetIntensity(800.f);
		HandLight->SetInnerConeAngle(18.f);
		HandLight->SetOuterConeAngle(35.f);
		HandLight->SetAttenuationRadius(800.f);
		HandLight->SetLightFalloffExponent(8.0f);
		HandLight->SetVolumetricScatteringIntensity(0.2f);
		HandLight->SetCastShadows(true);
		HandLight->bUseInverseSquaredFalloff = false;
		HandLight->bAffectsWorld = true;
		HandLight->SetCastVolumetricShadow(true);
		HandLight->CastDynamicShadows = true;

		HandLight->SetVisibility(false);
	}

	if (EquipWeaponMesh && HandLight)
	{
		bool bWeaponVisible = EquipWeaponMesh->IsVisible();
		/*HandLight->SetVisibility(bWeaponVisible);*/ 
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
 
	AActor* HitActor = ItemeTraceComponent->PerformLineTrace(false); 
	ABaseItem* LookItem = Cast<ABaseItem>(HitActor);
	if (InteractionWidget)
	{
		bool bCanPickUp = (NearByItem && NearByItem == LookItem);
		InteractionWidget->SetVisibility(bCanPickUp ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	}
	
	if (LookItem != NearByItem)
	{
		LookItem->SetOutLine(false);
	}
	else
	{
		LookItem->SetOutLine(true);
	}

	//View Punch 감쇠 로직 
	ASCHPlayerController* PC = Cast<ASCHPlayerController>(GetController());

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
				EnhancedInput->BindAction(PlayerController->ZoomAction, ETriggerEvent::Started, this, &ASCHCharacter::ZoomPressed);
				EnhancedInput->BindAction(PlayerController->ZoomAction, ETriggerEvent::Completed, this, &ASCHCharacter::ZoomReleased);
				EnhancedInput->BindAction(PlayerController->ZoomAction, ETriggerEvent::Canceled, this, &ASCHCharacter::ZoomReleased);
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
			if (PlayerController->LightAction)
			{
				EnhancedInput->BindAction(PlayerController->LightAction, ETriggerEvent::Started, this, &ASCHCharacter::LightControll);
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
	bSprint = true; 
	if(GetCharacterMovement())
	{
		GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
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
	if (bUIOpen || bSprint) return; 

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
					if (AnimArmInstance && P_ShotMontage)
					{
						AnimGunInstance->Montage_Play(P_ShotMontage);
					}
					if (AnimArmInstance && G_ShotMontage)
					{
						AnimArmInstance->Montage_Play(G_ShotMontage);
					}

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

	if (auto* PC = Cast<ASCHPlayerController>(UGameplayStatics::GetPlayerController(this,0)))
	{
		FireMode == EFireMode::Single ? PC->AddItemMessage(FText::FromString(TEXT("Single"))) : PC->AddItemMessage(FText::FromString(TEXT("Auto")));
	}
}

void ASCHCharacter::Reload(const FInputActionValue& Value)
{
	if (!EquipWeaponMesh->IsVisible()) return; 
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
				AnimArmInstance->Montage_Play(P_ReloadEmptyMontage,1.f);
			}
	
			if (AnimGunInstance && G_ReloadEmptyMontage)
			{
				AnimGunInstance->Montage_Play(G_ReloadEmptyMontage,1.f);
			}
		}
		//권총에 총알이 있을 때 - Reload Montage  
		else
		{
			if (AnimArmInstance && P_ReloadMontage)
			{
				AnimArmInstance->Montage_Play(P_ReloadMontage,1.f);
			}
			if (AnimGunInstance && G_ReloadMontage)
			{
				AnimGunInstance->Montage_Play(G_ReloadMontage,1.f);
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
	if (bInTransition) return;

	// 현재 표시 상태 기준 토글
	const bool bWantsEquip = !bShowWeapon; 
	bool IsWeapon = false; 
	for (auto& w : InventoryComponent->Items)
	{
		if (w.ItemID == "Pistol") IsWeapon = true; 
	}
	if (IsWeapon) {
		RequestEquipState(bWantsEquip);
	}
}
void ASCHCharacter::Interaction(const FInputActionValue& Value)
{
	ASCHPlayerController* PC = Cast<ASCHPlayerController>(GetController());
	if (!PC) return;
	
	FHitResult Hit; 
	const FRotator CameraRotation = PC->PlayerCameraManager->GetCameraRotation();
	const FVector Start = PC->PlayerCameraManager->GetCameraLocation(); 
	const FVector End = Start + (CameraRotation.Vector() * 300.f); 
	FCollisionQueryParams Parms; 
	Parms.AddIgnoredActor(this);

	if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_GameTraceChannel3, Parms))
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
void ASCHCharacter::LightControll(const FInputActionValue& Value)
{
	if (!SkeletalComp || !EquipWeaponMesh) return; 
	if (!SkeletalComp->IsVisible() || !EquipWeaponMesh->IsVisible()) return; 
	if (HandLight->IsVisible())
	{
		UGameplayStatics::PlaySoundAtLocation(this, FlashLighSound, GetActorLocation());
		HandLight->SetVisibility(false);
		SkeletalComp->SetCastShadow(false);
	}
	else
	{
		UGameplayStatics::PlaySoundAtLocation(this, FlashLighSound, GetActorLocation());
		HandLight->SetVisibility(true);
		HandLight->bAffectsWorld = true;
		HandLight->SetCastShadows(true);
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

float ASCHCharacter::GetHealth() const
{
	return Health; 
}

float ASCHCharacter::GetMaxHealth() const
{
	return MaxHealth; 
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

	if (IsZoom) RecoilMul *= 1.1f;
	else RecoilMul *= 1.4f;

	if (IsMoving) RecoilMul *= IsZoom ? 1.4f : 1.6f;
	
	if (bIsCrouched) RecoilMul *= 1.1f;

	if (FireMode == EFireMode::Auto) RecoilMul *= 1.4f;

	return RecoilMul;
}
float ASCHCharacter::GetSpreadMulByState() const
{
	float SpreadMul = 1.f;
	const bool IsMoving = GetVelocity().SizeSquared() > 100.0f;

	if (IsZoom)
		SpreadMul *= 0.8f;
	else
		SpreadMul *= 1.2f;

	if (IsMoving)
		SpreadMul *= IsZoom ? 1.2f : 1.4f;
	
	if (bIsCrouched)
		SpreadMul *= 1.0f;

	if (FireMode == EFireMode::Auto)
		SpreadMul *= 1.2f;

	return SpreadMul;
}
void ASCHCharacter::ChanagePlayerMoveByZoom(bool Enabled)
{
	if (UCharacterMovementComponent* Movement = GetCharacterMovement())
	{
		if (Enabled)
		{
			//상태 저장 
			SaveAcceleration = Movement->MaxAcceleration; 
			
			//움직임 감속 
			Movement->MaxWalkSpeed = Movement->MaxWalkSpeed * ZoomMoveScale;
			Movement->MaxAcceleration = Movement->MaxAcceleration * ZoomAcceleration;
		}
		else
		{
			//복구 
			Movement->MaxAcceleration = SaveAcceleration;
		}
	}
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
	
	MAG->SetVisibility(bEnabled);
	MAG->SetCastShadow(bEnabled); // 그림자

	MAG_C->SetVisibility(bEnabled);
	MAG_C->SetCastShadow(bEnabled); // 그림자
}
void ASCHCharacter::SetInTransition(bool b)
{
	bInTransition = b;
}

void ASCHCharacter::SetWeaponVisible(bool b)
{
	bShowWeapon = b;
}

void ASCHCharacter::RequestEquipState(bool bEquip)
{
	if (bInTransition) return;

	UAnimInstance* AnimA = SkeletalComp ? SkeletalComp->GetAnimInstance() : nullptr;
	if (!AnimA) return;

	AnimA->Montage_StopGroupByName(0.1f, FName("Weapon"));

	UAnimMontage* MontageToPlay = bEquip ? P_RaiseMontage : P_HolsterMontage;
	if (!MontageToPlay) return;

	bInTransition = true;
	bEquipPending = bEquip;

	AnimA->OnMontageEnded.RemoveDynamic(this, &ASCHCharacter::OnEquipMontageEnded);
	AnimA->OnMontageEnded.AddDynamic(this, &ASCHCharacter::OnEquipMontageEnded);

	AnimA->Montage_Play(MontageToPlay, 1.f);
}
void ASCHCharacter::OnEquipMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	// 어떤 이유든 종류 시 반드시 잠금 해제
	bInTransition = false;

	//Raise -> 보이게, Holster -> 숨김
	const bool bShow = bEquipPending; 
	SetWeaponVisible(bShow);         
}
void ASCHCharacter::ZoomPressed(const FInputActionValue& Value)
{
	ASCHPlayerController* PC = Cast<ASCHPlayerController>(GetController());

	if (bUIOpen || !PC) return; 
	if (!EquipWeaponMesh || !EquipWeaponMesh->IsVisible()) return;


	if (UCharacterMovementComponent* Movement = GetCharacterMovement())
	{
		if (bIsCrouched) Movement->MaxWalkSpeed = CrouchSpeed;
		else if (bSprint) Movement->MaxWalkSpeed = SprintSpeed;
		else Movement->MaxWalkSpeed = WalkSpeed;
	}
	IsZoom = true;
	ChanagePlayerMoveByZoom(IsZoom);
}
void ASCHCharacter::ZoomReleased(const FInputActionValue& Value)
{
	IsZoom = false; 
	ChanagePlayerMoveByZoom(IsZoom);
	if (UCharacterMovementComponent* Movement = GetCharacterMovement())
	{
		if (bIsCrouched) Movement->MaxWalkSpeed = CrouchSpeed;
		else if (bSprint) Movement->MaxWalkSpeed = SprintSpeed;
		else Movement->MaxWalkSpeed = WalkSpeed;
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
		InventoryComponent->ClearInventory(); 
		SetHealth(MaxHealth);
		SetHidePlayerAndWeqponComp(false);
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

	if (HitSound)
	{
		FTimerHandle HitSoundTimerHandle;
		GetWorldTimerManager().SetTimer(
			HitSoundTimerHandle,
			FTimerDelegate::CreateLambda([this]()
				{
					UGameplayStatics::PlaySoundAtLocation(
						this,
						HitSound,
						GetActorLocation()
					);
				}),
			0.22f,
			false
		);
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

int32 ASCHCharacter::AddDemoKill()
{
	DemoScore++;
	Score();
	return DemoScore;
}

int32 ASCHCharacter::AddBossKill()
{
	BossScore++;
	Score();
	return BossScore;
}

int32 ASCHCharacter::Score()
{
	HighScore = BossScore * 200 + DemoScore * 30;
	return HighScore;
}

int32 ASCHCharacter::GetHighScore()
{
	return Score();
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
