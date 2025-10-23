#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Item/Public/HealingItem.h"
#include "Item/Public/StaminaItem.h"
#include "SCHCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UCapsuleComponent;
struct FInputActionValue;

UCLASS()
class PROJECTSCH_API ASCHCharacter : public ACharacter
{
	GENERATED_BODY()

public:

	ASCHCharacter();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	UCameraComponent* Camera;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	UCapsuleComponent* CapsuleComp;

protected:
	virtual void BeginPlay() override;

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

public:
	UFUNCTION()
	void AddHealth(float Amount);
	UFUNCTION()
	void AddStamina(float Amount);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Status")
	float Health;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Status")
	float Stamina;
	UPROPERTY(VisibleAnywhere, Category = "Status")
	float MaxHealth; 
	UPROPERTY(VisibleAnywhere, Category = "Status")
	float MaxStamina;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MoveSpeed")
	float WalkSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MoveSpeed")
	float SprintSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MoveSpeed")
	float CrouchSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MoveSpeed")
	float ProneSpeed;

private:

};
