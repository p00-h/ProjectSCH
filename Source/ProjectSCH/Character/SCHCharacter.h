#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SCHCharacter.generated.h"


class USpringArmComponent;
class UCameraComponent;
class UCapsuleComponent;
struct FInputActionValue;
class AHealingItem;
class AStaminaItem; 
class USkeletalMeshComponent;
class UBulletTraceComponent;
class ABaseItem;
class UItemeTraceComponent;
class AAmmoBoxItem;

UCLASS()
class PROJECTSCH_API ASCHCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ASCHCharacter();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	USpringArmComponent* SpringArm;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	UCameraComponent* Camera;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	UCapsuleComponent* CapsuleComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	USkeletalMeshComponent* SkeletalComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
	USkeletalMeshComponent* EquipWeaponMesh;
	UPROPERTY()
	UBulletTraceComponent* BulletTraceComponent;
	UPROPERTY()
	UItemeTraceComponent* ItemeTraceComponent;
protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override; 
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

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
	void Fire(const FInputActionValue& Value);
	UFUNCTION()
	void Reload(const FInputActionValue& Value);

public:
	UFUNCTION()
	void AddHealth(float Amount);
	UFUNCTION()
	void AddStamina(float Amount);
	UFUNCTION()
	int32 GetAmmoBoxIndex() const;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Status")
	float Health;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Status")
	float Stamina;
	UPROPERTY(VisibleAnywhere, Category = "Status")
	float MaxHealth; 
	UPROPERTY(VisibleAnywhere, Category = "Status")
	float MaxStamina;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Weapon")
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

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MoveSpeed")
	float WalkSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MoveSpeed")
	float SprintSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MoveSpeed")
	float CrouchSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MoveSpeed")
	float ProneSpeed;

	ABaseItem* NearByItem;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="UI")
	TSubclassOf<UUserWidget> InteractionActor;
	UPROPERTY()
	UUserWidget* InteractionWidget; 

};