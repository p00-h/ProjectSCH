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
    float FireFlashIntensity = 0.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) 
    bool bFireFlashVisible = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FLinearColor FireFlashColor = FLinearColor::White;
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    bool bHandLightVisible = false; 
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 Score = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 DemoKillCount = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 BossKillCount = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TArray<FInventorySlot> Inv;
};