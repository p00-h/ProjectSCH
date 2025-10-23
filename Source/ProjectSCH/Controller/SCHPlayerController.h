#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "SCHPlayerController.generated.h"

class UInputMappingContext;
class UInputAction;
class ULineTraceComp;

UCLASS()
class PROJECTSCH_API ASCHPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	ASCHPlayerController();

	virtual void Tick(float DeltaTime) override;

	UPROPERTY()
	ULineTraceComp* LineTraceComp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputMappingContext* InputMappingContext;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* WalkAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* LookAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* SprintAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* CrouchAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* ProneAction;

protected:
	virtual void BeginPlay() override;
};
