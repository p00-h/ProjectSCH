#include "SCHPlayerController.h"
#include "EnhancedInputSubsystems.h"



ASCHPlayerController::ASCHPlayerController() : InputMappingContext(nullptr), WalkAction(nullptr), LookAction(nullptr), SprintAction(nullptr), CrouchAction(nullptr), ProneAction(nullptr), ZoomAction(nullptr)
{
}

void ASCHPlayerController::BeginPlay()
{
	Super::BeginPlay();
	if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			if (InputMappingContext)
			{
				Subsystem->AddMappingContext(InputMappingContext, 0);
			}
		}
	}
}