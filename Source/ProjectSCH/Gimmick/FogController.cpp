// Fill out your copyright notice in the Description page of Project Settings.


#include "FogController.h"
#include "Engine/ExponentialHeightFog.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "Character/SCHCharacter.h"
#include "Components/SpotLightComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

AFogController::AFogController()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AFogController::BeginPlay()
{
    Super::BeginPlay();
    UE_LOG(LogTemp, Warning, TEXT("FogController: BeginPlay called"));

    Player = Cast<ASCHCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
    if (!Player)
    {
        UE_LOG(LogTemp, Warning, TEXT("[FogController] Player not found."));
        return;
    }

    Flashlight = Player->HandLight;
    if (!Flashlight)
    {
        UE_LOG(LogTemp, Warning, TEXT("[FogController] HandLight not found on Player."));
        return;
    }

    CreateHorrorFog();
    SpawnDustFX();
}

void AFogController::CreateHorrorFog()
{
    UWorld* World = GetWorld();
    if (!World) return;

    FogActor = World->SpawnActor<AExponentialHeightFog>();
    if (!FogActor)
    {
        UE_LOG(LogTemp, Warning, TEXT("FogController: FogActor spawn failed"));
        return;
    }

    UExponentialHeightFogComponent* FogComp = FogActor->GetComponent();
    if (!FogComp) return;

    FogComp->SetVolumetricFog(true);
    FogComp->SetFogDensity(0.5f);
    FogComp->SetStartDistance(50.0f);
    FogComp->SetFogInscatteringColor(FLinearColor(0.25f, 0.28f, 0.3f));
    FogComp->SetVolumetricFogExtinctionScale(4.5f);
    FogComp->SetVolumetricFogScatteringDistribution(-0.1f);
    FogComp->SetVolumetricFogAlbedo(FLinearColor(0.7f, 0.7f, 0.75f).ToFColor(true));
}

void AFogController::SpawnDustFX()
{
    if (!DustFX || !Flashlight) return;

    DustInstance = UNiagaraFunctionLibrary::SpawnSystemAttached(
        DustFX,
        Flashlight,
        NAME_None,
        FVector::ZeroVector,
        FRotator::ZeroRotator,
        EAttachLocation::KeepRelativeOffset,
        true
    );
}

void AFogController::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!Player || !Flashlight)
    {
        Player = Cast<ASCHCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
        if (Player)
        {
            Flashlight = Player->HandLight;
            UE_LOG(LogTemp, Warning, TEXT("[FogController] Player/Flashlight reconnected after level change."));
            SpawnDustFX();
        }
    }
    
    if (!Flashlight) return;

    const bool bFlashlightOn = Flashlight->IsVisible();

    if (!bFlashlightOn)
    {
        if (DustInstance)
        {
            DustInstance->Deactivate();
        }

        if (FogActor)
        {
            UExponentialHeightFogComponent* FogComp = FogActor->GetComponent();
            if (FogComp)
            {
                float CurrentDensity = FogComp->FogDensity;
                float NewDensity = FMath::FInterpTo(CurrentDensity, 0.0f, DeltaTime, 3.0f);
                FogComp->SetFogDensity(NewDensity);
                FogComp->MarkRenderStateDirty();
            }
        }
        return;
    }

    if (bFlashlightOn && DustFX && !DustInstance)
    {
        DustInstance = UNiagaraFunctionLibrary::SpawnSystemAttached(
            DustFX,
            Flashlight,
            NAME_None,
            FVector::ZeroVector,
            FRotator::ZeroRotator,
            EAttachLocation::KeepRelativeOffset,
            true
        );
        if (DustInstance)
        {
            DustInstance->Activate();
        }
    }
    else if (bFlashlightOn && DustInstance && !DustInstance->IsActive())
    {
        DustInstance->Activate();
    }

    UpdateFogDensity(DeltaTime);

    if (DustInstance)
    {
        const FVector Loc = Flashlight->GetComponentLocation();
        DustInstance->SetWorldLocation(Loc + Flashlight->GetForwardVector() * 150.0f);
    }
}

void AFogController::UpdateFogDensity(float DeltaTime)
{
    if (!FogActor || !Flashlight) return;

    UExponentialHeightFogComponent* FogComp = FogActor->GetComponent();
    if (!FogComp) return;

    const FVector LightDir = Flashlight->GetForwardVector();
    const FVector PlayerDir = Player ? Player->GetActorForwardVector() : LightDir;

    const float Alignment = FVector::DotProduct(LightDir, PlayerDir);
    const float TargetDensity = FMath::Lerp(0.55f, 0.25f, (Alignment + 1.0f) * 0.5f);

    float CurrentDensity = FogComp->FogDensity;
    float NewDensity = FMath::FInterpTo(CurrentDensity, TargetDensity, DeltaTime, 2.0f);
    FogComp->SetFogDensity(NewDensity);
    FogComp->MarkRenderStateDirty();
}