// Fill out your copyright notice in the Description page of Project Settings.


// FogController.cpp

#include "FogController.h"
#include "Engine/ExponentialHeightFog.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "Character/SCHCharacter.h"
#include "Components/SpotLightComponent.h"
#include "Kismet/GameplayStatics.h"
#include "EngineUtils.h" // TActorIterator

AFogController::AFogController()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AFogController::BeginPlay()
{
    Super::BeginPlay();
    Player = Cast<ASCHCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
    Flashlight = Player ? Player->HandLight : nullptr;

    CreateOrAdoptFog();
    SpawnOrReattachDust();
}

void AFogController::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    RebindIfNeeded();
    if (!Flashlight) return;

    const bool bFlashlightOn = Flashlight->IsVisible();

    if (!bFlashlightOn)
    {
        if (DustInstance) DustInstance->Deactivate();

        if (FogActor)
        {
            if (UExponentialHeightFogComponent* FogComp = FogActor->GetComponent())
            {
                const float NewDensity = FMath::FInterpTo(FogComp->FogDensity, 0.0f, DeltaTime, 3.0f);
                FogComp->SetFogDensity(NewDensity);
                FogComp->MarkRenderStateDirty();
            }
        }
        return;
    }

    if (bFlashlightOn)
    {
        if (!DustInstance) SpawnOrReattachDust();
        else if (!DustInstance->IsActive()) DustInstance->Activate();
    }

    UpdateFogDensity(DeltaTime);

    if (DustInstance)
    {
        const FVector Loc = Flashlight->GetComponentLocation();
        DustInstance->SetWorldLocation(Loc + Flashlight->GetForwardVector() * 150.0f);
    }
}

void AFogController::RebindIfNeeded()
{
    if (!IsValid(Player) || Player->GetWorld() != GetWorld())
    {
        Player = Cast<ASCHCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
        Flashlight = nullptr;
    }

    if (!IsValid(Flashlight) || (Flashlight && Flashlight->GetWorld() != GetWorld()))
    {
        Flashlight = Player ? Player->HandLight : nullptr;
        SpawnOrReattachDust();
    }

    if (!IsValid(FogActor) || FogActor->GetWorld() != GetWorld())
    {
        CreateOrAdoptFog();
    }
}

void AFogController::RebindPlayer(ASCHCharacter* NewPlayer)
{
    Player = NewPlayer;
    Flashlight = Player ? Player->HandLight : nullptr;
    SpawnOrReattachDust();
}

void AFogController::CreateOrAdoptFog()
{
    TActorIterator<AExponentialHeightFog> It(GetWorld());
    if (It)
    {
        FogActor = *It;
    }

    if (!FogActor)
    {
        FogActor = GetWorld()->SpawnActor<AExponentialHeightFog>();
    }
    if (!FogActor) return;

    if (UExponentialHeightFogComponent* FogComp = FogActor->GetComponent())
    {
        FogComp->SetFogInscatteringColor(FLinearColor(0.05f, 0.1f, 0.2f));
        FogComp->SetVolumetricFogAlbedo(FLinearColor(0.08f, 0.12f, 0.2f).ToFColor(true));
        FogComp->SetStartDistance(50.0f);
        FogComp->SetFogDensity(0.8f);
        FogComp->SetFogHeightFalloff(0.3f);
        FogComp->SetVolumetricFog(true);
        FogComp->SetVolumetricFogScatteringDistribution(0.0f); 
        FogComp->SetVolumetricFogExtinctionScale(1.2f);
        FogComp->SetVolumetricFogDistance(4000.0f);
        FogComp->MarkRenderStateDirty();
    }
}

void AFogController::SpawnOrReattachDust()
{
    if (!DustFX || !Flashlight) return;

    if (IsValid(DustInstance))
    {
        DustInstance->DeactivateImmediate();
        DustInstance = nullptr;
    }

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

void AFogController::UpdateFogDensity(float DeltaTime)
{
    if (!FogActor || !Flashlight) return;

    if (UExponentialHeightFogComponent* FogComp = FogActor->GetComponent())
    {
        const FVector LightDir  = Flashlight->GetForwardVector();
        const FVector PlayerDir = IsValid(Player) ? Player->GetActorForwardVector() : LightDir;

        const float Alignment    = FVector::DotProduct(LightDir, PlayerDir);
        const float TargetDensity= FMath::Lerp(0.55f, 0.25f, (Alignment + 1.0f) * 0.5f);

        const float NewDensity   = FMath::FInterpTo(FogComp->FogDensity, TargetDensity, DeltaTime, 2.0f);
        FogComp->SetFogDensity(NewDensity);
        FogComp->MarkRenderStateDirty();
    }
}