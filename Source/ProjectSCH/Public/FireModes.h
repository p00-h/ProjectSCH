#pragma once
#include "CoreMinimal.h"

UENUM(BlueprintType)
enum class EFireMode : uint8
{
	Single UMETA(DisplayName = "Single"),
	Auto   UMETA(DisplayName = "Auto")
};