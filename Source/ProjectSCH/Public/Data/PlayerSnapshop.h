#pragma once
#include "CoreMinimal.h"
#include "Inventory/InventoryComponent.h"
#include "PlayerSnapshop.generated.h"

class UInventoryComponent;
class ABaseItem; 
class ASCHCharacter;

USTRUCT(BlueprintType)
struct PROJECTSCH_API FPlayerSnapshot {
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite) 
    float Health = 100.0f; 
    UPROPERTY(EditAnywhere, BlueprintReadWrite) 
    float Stamina = 100.0f; 
    UPROPERTY(EditAnywhere,BlueprintReadWrite)
    TSoftObjectPtr<USkeletalMesh> EquippedWeaponMesh;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) 
    int32 CurrentAmmo = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TArray<int32> TotalAmmoBox;
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    bool bWeaponVisible = false; 

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TArray<FInventorySlot> Inv;
};