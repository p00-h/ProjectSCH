// Fill out your copyright notice in the Description page of Project Settings.


#include "Gimmick/DollLamp.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SphereComponent.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ADollLamp::ADollLamp()
{
 	PrimaryActorTick.bCanEverTick = false;
    
    	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    	SetRootComponent(Root);
    
    	DollMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DollMesh"));
    	DollMesh->SetupAttachment(Root);
    
    	DollLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("DollLight"));
    	DollLight->SetupAttachment(DollMesh);
    	DollLight->SetIntensity(3000.f);
		DollLight->SetVisibility(false); 
    
    	Proximity = CreateDefaultSubobject<USphereComponent>(TEXT("Proximity"));
    	Proximity->SetupAttachment(Root);
    	Proximity->SetSphereRadius(300.f);
    	Proximity->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    	Proximity->SetCollisionResponseToAllChannels(ECR_Ignore);
    	Proximity->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

}

// Called when the game starts or when spawned
void ADollLamp::BeginPlay()
{
	Super::BeginPlay();

	PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

	Proximity->OnComponentBeginOverlap.AddDynamic(this, &ADollLamp::OnProximityBegin);
	Proximity->OnComponentEndOverlap.AddDynamic(this, &ADollLamp::OnProximityEnd);
}

void ADollLamp::BlinkTick()
{
	if (!DollLight)
	{
		GetWorldTimerManager().ClearTimer(BlinkHandle);
		return;
	}

	DollLight->ToggleVisibility();
	--RemainingBlinks;

	if (RemainingBlinks <= 0)
	{
		GetWorldTimerManager().ClearTimer(BlinkHandle);
		
		if (bPlayerNearby)
			DollLight->SetVisibility(true);
		else
			DollLight->SetVisibility(false); 
	}
}

void ADollLamp::StartFlicker()
{
	if (GetWorldTimerManager().IsTimerActive(FlickerHandle)) return;

	GetWorldTimerManager().SetTimer(
		FlickerHandle, this, &ADollLamp::ToggleLight, 5.0f, true
	);
}

void ADollLamp::StopFlicker()
{
	GetWorldTimerManager().ClearTimer(FlickerHandle);
	GetWorldTimerManager().ClearTimer(BlinkHandle);
	RemainingBlinks = 0;
}

void ADollLamp::ToggleLight()
{
	if (!bPlayerNearby || !DollLight) return; 

	RemainingBlinks = 4;
	
	GetWorldTimerManager().SetTimer(
		BlinkHandle, this, &ADollLamp::BlinkTick, BlinkInterval, true
	);
}

void ADollLamp::OnProximityBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || OtherActor != PlayerPawn) return;
	if (bPlayerNearby) return;                

	bPlayerNearby = true;
	DollLight->SetVisibility(true);          
	StartFlicker();                           
}

void ADollLamp::OnProximityEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex)
{
	if (!OtherActor || OtherActor != PlayerPawn) return;

	bPlayerNearby = false;
	StopFlicker();                           
	if (DollLight) DollLight->SetVisibility(false); 
}


