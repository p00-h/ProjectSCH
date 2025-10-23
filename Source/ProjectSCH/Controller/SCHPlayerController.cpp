#include "SCHPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "LineTrace/LineTraceComp.h"

ASCHPlayerController::ASCHPlayerController() : InputMappingContext(nullptr), WalkAction(nullptr), LookAction(nullptr), SprintAction(nullptr), CrouchAction(nullptr), ProneAction(nullptr)
{
	LineTraceComp = CreateDefaultSubobject<ULineTraceComp>(TEXT("LineTraceComp"));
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
void ASCHPlayerController::Tick(float DeltaTime)
{
	if (LineTraceComp) {
		LineTraceComp->PerformLineTrace(); 
	}
}
