
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Perception/AIPerceptionStimuliSourceComponent.h"
#include "PlayerDemoCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
struct FInputActionValue;

UCLASS()
class PROJECTSCH_API APlayerDemoCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	APlayerDemoCharacter();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	USpringArmComponent* SpringArm;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	UCameraComponent* Camera;

	/* AI °¨Áö¿ë */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	UAIPerceptionStimuliSourceComponent* StimuliSource;

protected:
	void BeginPlay();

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

private:	
	float WalkSpeed;
	float SprintSpeed;
	float CrouchSpeed;
	float ProneSpeed;
};
