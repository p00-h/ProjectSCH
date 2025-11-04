// Fill out your copyright notice in the Description page of Project Settings.


#include "Gimmick/MessageTrigger.h"
#include "GameFramework/Character.h"
#include "Components/TextRenderComponent.h"
#include "Kismet/GameplayStatics.h"

AMessageTrigger::AMessageTrigger()
{
	PrimaryActorTick.bCanEverTick = false;

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	TriggerBox->SetupAttachment(Root);
	TriggerBox->SetBoxExtent(FVector(150.f, 150.f, 150.f));
	TriggerBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	TriggerBox->SetCollisionResponseToAllChannels(ECR_Ignore);
	TriggerBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	TriggerBox->SetGenerateOverlapEvents(true);

	MessageText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("MessageText"));
	MessageText->SetupAttachment(Root);
	MessageText->SetHorizontalAlignment(EHTA_Center);
	MessageText->SetVerticalAlignment(EVRTA_TextCenter);
	MessageText->SetWorldSize(40.f);
	MessageText->SetTextRenderColor(TextColor);
	MessageText->SetText(Message);
	MessageText->SetHiddenInGame(true);
	MessageText->SetRelativeLocation(FVector(0.f, 0.f, 150.f));
}

void AMessageTrigger::BeginPlay()
{
	Super::BeginPlay();

	TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &AMessageTrigger::OnOverlapBegin);
	TriggerBox->OnComponentEndOverlap.AddDynamic(this, &AMessageTrigger::OnOverlapEnd);

	MessageText->SetHiddenInGame(true);
}

void AMessageTrigger::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
									 UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
									 bool bFromSweep, const FHitResult& SweepResult)
{
	if (Cast<ACharacter>(OtherActor))
	{
		MessageText->SetHiddenInGame(false);
	}
}

void AMessageTrigger::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
								   UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (Cast<ACharacter>(OtherActor))
	{
		MessageText->SetHiddenInGame(true);
	}
}

