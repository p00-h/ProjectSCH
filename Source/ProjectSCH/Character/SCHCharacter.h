#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Game/SCHGameInstance.h"
#include "NiagaraSystem.h"
#include "NiagaraFunctionLibrary.h"
#include "FireModes.h"
#include "SCHCharacter.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHealthChanged, float, NewHealth);

class USpringArmComponent;
class UCameraComponent;
class UCapsuleComponent;
struct FInputActionValue;
class USpotLightComponent;
class UStaticMeshComponent;
class AHealingItem;
class USkeletalMeshComponent;
class UBulletTraceComponent;
class ABaseItem;
class UItemeTraceComponent;
class AAmmoBoxItem;
class UInventoryComponent;
class UPointLightComponent;
class UAudioComponent;
enum class EFireMode : uint8;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnFireStarted);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnFireStopped);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAmmoChanged, int32, NewAmmo);

UCLASS()
class PROJECTSCH_API ASCHCharacter : public ACharacter
{
	GENERATED_BODY()

protected:
	UPROPERTY(BlueprintAssignable, Category="Weapon")
	FOnFireStarted OnFireStarted;

	UPROPERTY(BlueprintAssignable, Category="Weapon")
	FOnFireStopped OnFireStopped;

	UPROPERTY(BlueprintAssignable, Category="Weapon")
	FOnAmmoChanged OnAmmoChanged;

	UFUNCTION(BlueprintPure, Category="Weapon")
	int32 GetCurrentAmmo() const { return CurrentAmmoCount; }

public:
	ASCHCharacter();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	USpringArmComponent* SpringArm;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	UCameraComponent* Camera;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	UCapsuleComponent* CapsuleComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Camera")
	USkeletalMeshComponent* SkeletalComp;

	/*UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
	USkeletalMeshComponent* EquipWeaponMesh;*/

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon");
	TObjectPtr<class USkeletalMeshComponent> EquipWeaponMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UStaticMeshComponent* PistolLightMesh;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MAG")
	UStaticMeshComponent* MAG;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MAG_C")
	UStaticMeshComponent* MAG_C;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HandLight")
	USpotLightComponent* HandLight;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "FireFlash")
	UPointLightComponent* FireFlash;
	UPROPERTY()
	UBulletTraceComponent* BulletTraceComponent;
	UPROPERTY()
	UItemeTraceComponent* ItemeTraceComponent;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Inventory", meta = (AllowPrivateAccess = "true"))
	UInventoryComponent* InventoryComponent;

	UFUNCTION(BlueprintCallable)
	void SetHidePlayerAndWeqponComp(bool bEnabled);

	UFUNCTION(BlueprintCallable)
	void ChanagePlayerMoveByZoom(bool Enabled);

	UFUNCTION(BlueprintImplementableEvent, Category = "Character|Stat")
	void OnHealthChangedEvent(float NewHealth);
private:
	//캐릭터가 인벤토리를 보유 
	UPROPERTY(EditDefaultsOnly, Category="UI")
	TSubclassOf<UUserWidget> MainHUDWidgetClass; 
protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	FTimerHandle MuzzleLightTimer;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	UUserWidget* MainHUDWidget;
	
	// 데미지 피격 - TakeDamage()
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,class AController* EventInstigator, class AActor* DamageCauser) override;
	UFUNCTION(BlueprintCallable)
	void OnTakeDamage(); 

	UFUNCTION()
	void Walk(const FInputActionValue& Value);
	UFUNCTION()
	void Look(const FInputActionValue& Value);
	UFUNCTION()
	void SprintStart(const FInputActionValue& Value);
	UFUNCTION()
	void SprintEnd(const FInputActionValue& Value);
	UFUNCTION()
	void CrouchStart(const FInputActionValue& Value);
	UFUNCTION()
	void CrouchEnd(const FInputActionValue& Value);
	UFUNCTION()
	void ProneStart(const FInputActionValue& Value);
	UFUNCTION()
	void ProneEnd(const FInputActionValue& Value);
	UFUNCTION()
	void PickUp(const FInputActionValue& Value);
	UFUNCTION()
	void Fire();
	UFUNCTION(BlueprintCallable)
	void FireStart(const FInputActionValue& Value);
	UFUNCTION()
	void FireStop(const FInputActionValue& Value);
	UFUNCTION()
	void Reload(const FInputActionValue& Value);
	UFUNCTION()
	void ZoomPressed(const FInputActionValue& Value);
	UFUNCTION()
	void ZoomReleased(const FInputActionValue& Value);

	UFUNCTION()
	void ToggleFire(const FInputActionValue& Value);
	UFUNCTION()
	void ToggleInventory(const FInputActionValue& Value);
	UFUNCTION()
	void LowerPistol(const FInputActionValue& Value);
	UFUNCTION()
	void Interaction(const FInputActionValue& Value);
	UFUNCTION()
	void LightControll(const FInputActionValue& Value);
public:
	UFUNCTION()
	void AddHealth(float Amount);

	UFUNCTION(BlueprintCallable)
	void RequestEquipState(bool bEquip);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sound")
	USoundBase* FlashLighSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* LowHeartSound; //사운드 변수

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sound")
	UAudioComponent* LowHeartAudioComp; //사운드 컴포넌트 변수

	void PlayHeartSound();
	void StopHeartSound();

	bool bWalk; 
	bool bSprint; 
	//Level 전환 시 인벤토리 복원을 위해 통째로 반환 
	UFUNCTION()
	TArray<FInventorySlot> GetInventorySnapshot();
	

	UFUNCTION(BlueprintPure)
	float GetHealth() const;
	UFUNCTION(BlueprintPure)

	float GetMaxHealth() const;

	UFUNCTION(BlueprintPure)
	int32 GetAmmoBoxIndex() const;
	UFUNCTION(BlueprintPure)
	int32 GetCurrAmmo() const;
	UFUNCTION(BlueprintPure)
	int32 GetMaxAmmo() const;
	UFUNCTION(BlueprintPure)
	int32 GetTotalAmmoCount() const;
	UFUNCTION() 
	bool GetIsEquipWeapon() const; 
	UFUNCTION(BlueprintCallable)
	UInventoryComponent* GetInventory() const;

	UFUNCTION(BlueprintCallable) 
	float SetHealth(float Amount);
	UFUNCTION(BlueprintCallable)
	void SetCurrAmmo(int32 Ammo);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sound")
	USoundBase* ItemPickupSound;

	UFUNCTION(BlueprintCallable, Category="Weapon")
	USkeletalMesh* GetEquippedWeaponMesh() const; 
			
	UPROPERTY(BlueprintAssignable, Category = "Character|Stat")
	FOnHealthChanged OnHealthChanged;


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Status")
	float Health;
	UPROPERTY(VisibleAnywhere, Category = "Status")
	float MaxHealth;
	UPROPERTY(EditAnywhere, Category = "Status")
	float AttackDamage; 

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	int32 CurrentAmmoCount;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	TArray<int32> TotalAmmoBox;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	int32 NeedAmmo;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	int32 MaxAmmoCount;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Montage")
	TObjectPtr<UAnimMontage> P_ShotMontage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Montage")
	TObjectPtr<UAnimMontage> G_ShotMontage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Montage")
	TObjectPtr<UAnimMontage> P_ReloadEmptyMontage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Montage")
	TObjectPtr<UAnimMontage> G_ReloadEmptyMontage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Montage")
	TObjectPtr<UAnimMontage> P_ReloadMontage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Montage")
	TObjectPtr<UAnimMontage> G_ReloadMontage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Montage")
	TObjectPtr<UAnimMontage> P_RaiseMontage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Montage")
	TObjectPtr<UAnimMontage> P_HolsterMontage;


	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sound")
	USoundBase* EquipSFX = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sound")
	USoundBase* ReloadSFX = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MoveSpeed")
	float WalkSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MoveSpeed")
	float SprintSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MoveSpeed")
	float CrouchSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MoveSpeed")
	float ProneSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mouse")
	float MouseSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flashlight")
	float DelayBeforeBlink; // 라이트 깜빡이기 까지 지연 시간
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flashlight")
	float BlinkDuration; // 깜빡이는 총 지속시간
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flashlight")
	float BlinkInterval; // 깜빡일 때 토글 간격
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flashlight")
	bool bEndStateOn; // 깜빡이 완료 후 최종 상태

public:
	// Item
	ABaseItem* NearByItem;

	UPROPERTY()
	TWeakObjectPtr<class ABaseItem> FocusItem;
	// Inventory 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	bool InventoryLocked = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	bool bUIOpen = false; 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	bool IsFire = false; 


	// Zoom
	float DefaultFOV;
	float ZoomFOV;
	float SaveAcceleration;
	UPROPERTY(BlueprintReadWrite, Category = "Zoom")
	float ZoomSpeed;
	UPROPERTY(BlueprintReadWrite, Category = "Zoom")
	float ZoomAcceleration;
	UPROPERTY(BlueprintReadWrite, Category = "Zoom")
	float ZoomMoveScale;
	UPROPERTY(BlueprintReadOnly, Category = "Zoom")
	bool IsZoom;

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	TSubclassOf<UUserWidget> InteractionActor;
	UPROPERTY()
	UUserWidget* InteractionWidget;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crouch")
	FVector CrouchEyeOffset;
	UPROPERTY(EditDefaultsOnly, Category = "Crouch")
	float CrouchedHalfHeight;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mouse")
	float MaxPitch;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mouse")
	float LowPitch;
public:
	//감쇠 업데이트 저장 
	float RecoilPitch;
	float RecoilYaw; 
	//감쇠 이전 값 저장 
	float OldPitch; 
	float OldYaw; 
	//View Punch 카메라 흔들림 = 무기별 기본 반동 값 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Recoil")
	float KickPitch;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Recoil")
	float KickYaw; 
	//감쇠 속도 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Recoil")
	float InterpSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Recoil")
	float BaseInterpSpeed;
	//상태에 따른 Recoil | SpreadHalfAngle가중치 
	UFUNCTION() 
	float GetSpreadMulByState() const; 
	UFUNCTION()
	float GetRecoilMulByState() const; 

public:
	//단발 | 연사 상태 
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category="Weapon | Fire")
	EFireMode FireMode;

	//단발 | 연사 발사 속도 RPM 
	UPROPERTY(EditAnywhere, Category = "Weapon | Fire")
	float SingleFireRPM; 
	UPROPERTY(EditAnywhere, Category = "Weapon | Fire")
	float AutoFireRPM; 

	UPROPERTY(EditAnywhere, BlueprintReadWrite ,Category = "Weapon | State")
	bool bInTransition = false;
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Weapon | State")
	bool bShowWeapon = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon | State")
	bool bEquipPending = false; 
	UFUNCTION()
	void OnEquipMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	void SetInTransition(bool b);

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	void SetWeaponVisible(bool b);

	//Fire() - Completed TriggerEvnet 발생 시간 - UPdate 변수 
	float LastFireTime; 
	FTimerHandle AutoFireTimer;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "FX")
	UNiagaraSystem* HitBloodFX;
	FHitResult ShotHit;
		
	int32 Score();
	UFUNCTION(BlueprintCallable)
	int32 GetHighScore();
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Score")
	int32 HighScore = 0;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Score")
	int32 BossScore;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Score")
	int32 DemoScore;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* HitSound;
	int32 AddDemoKill();
	int32 AddBossKill();
private:
	float DefaultHalfHeight;
	float TargetHalfHeight;
	float CurrentHalfHeight;
	float CapsuleInterpSpeed;
	bool bIsCrouchingSmooth;

	FTimerHandle TimerHandle_Delay;
	FTimerHandle TimerHandle_Blink;
	FTimerHandle TimerHandle_EndBlink;

	bool IsBlinking;
	bool LightOn;

	void BeginBlinkSequence();
	void ToggleHandLight();
	void FinishBlinkSequence();
	void ClearBlinkTimers();
	
};