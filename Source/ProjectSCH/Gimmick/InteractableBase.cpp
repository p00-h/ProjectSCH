// Fill out your copyright notice in the Description page of Project Settings.


#include "Gimmick/InteractableBase.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Controller/SCHPlayerController.h"

AInteractableBase::AInteractableBase()
{
	PrimaryActorTick.bCanEverTick = false;

	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	SetRootComponent(MeshComp);

	InteractionZone = CreateDefaultSubobject<UBoxComponent>(TEXT("InteractionZone"));
	InteractionZone->SetupAttachment(RootComponent);
	InteractionZone->SetBoxExtent(FVector(150.f, 150.f, 200.f));

	InteractText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("InteractText"));
	InteractText->SetupAttachment(RootComponent);
	InteractText->SetText(FText::FromString(TEXT("Press E")));
	InteractText->SetRelativeRotation(FRotator(0.0f, 0.0f, 90.0f));
	InteractText->SetWorldSize(20.f);
	InteractText->SetVisibility(false);

	TextLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("TextLight"));
	TextLight->SetupAttachment(InteractText);
	TextLight->SetIntensity(200.f);
	TextLight->SetLightColor(FLinearColor(1.f, 0.9f, 0.7f));
	TextLight->SetAttenuationRadius(200.f);
	TextLight->SetVisibility(false);

	bPlayerInRange = false;
	// bEKeyPressed = false;
	// bUpPressed = false;
	// bDownPressed = false;

	bIsInteracting = false;
	
	CachedCharacter = nullptr;
	CachedController = nullptr;
}

void AInteractableBase::BeginPlay()
{
	Super::BeginPlay();
	InteractionZone->OnComponentBeginOverlap.AddDynamic(this, &AInteractableBase::OnOverlapBegin);
	InteractionZone->OnComponentEndOverlap.AddDynamic(this, &AInteractableBase::OnOverlapEnd);
}

/*void AInteractableBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bPlayerInRange || !CachedController) return;

	if (CachedController->IsInputKeyDown(EKeys::E))
	{
		if (!bEKeyPressed)
		{
			HandleInteract();
			bEKeyPressed = true;
		}
	}
	else bEKeyPressed = false;

	if (CachedController->IsInputKeyDown(EKeys::W))
	{
		if (!bUpPressed)
		{
			HandleMoveUp();
			bUpPressed = true;
		}
	}
	else bUpPressed = false;

	if (CachedController->IsInputKeyDown(EKeys::S))
	{
		if (!bDownPressed)
		{
			HandleMoveDown();
			bDownPressed = true;
		}
	}
	else bDownPressed = false;
}*/

void AInteractableBase::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
                                       UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
                                       bool bFromSweep, const FHitResult& SweepResult)
{
	OnPlayerEnter(OtherActor);
}

void AInteractableBase::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
                                     UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	OnPlayerExit(OtherActor);
}

void AInteractableBase::OnPlayerEnter(AActor* OtherActor)
{
	CachedCharacter = Cast<ACharacter>(OtherActor);
	if (!CachedCharacter) return;
	
	CachedController = Cast<APlayerController>(CachedCharacter->GetController());
	bPlayerInRange = true;
	
	ShowInteractUI(true);

	if (CachedController)
	{
		BindInput(CachedController);
	}
}

void AInteractableBase::OnPlayerExit(AActor* OtherActor)
{
	if (OtherActor == CachedCharacter)
	{
		if (bIsInteracting && CachedCharacter && CachedController)
		{
			CachedCharacter->EnableInput(CachedController);
			bIsInteracting = false;
		}

		UnbindInput();
		
		CachedCharacter = nullptr;
		CachedController = nullptr;
		bPlayerInRange = false;
		ShowInteractUI(false);
	}
}

void AInteractableBase::ShowInteractUI(bool bShow)
{
	InteractText->SetVisibility(bShow);
	TextLight->SetVisibility(bShow);
}

void AInteractableBase::BindInput(APlayerController* PC)
{
	if (bInputBound || !PC) return;

	EnableInput(PC);

	check(InputComponent);

	InputComponent->ClearActionBindings();

	InputComponent->BindKey(EKeys::E, IE_Pressed, this, &AInteractableBase::OnInteractPressed);
	InputComponent->BindKey(EKeys::W, IE_Pressed, this, &AInteractableBase::OnUpPressed);
	InputComponent->BindKey(EKeys::S, IE_Pressed, this, &AInteractableBase::OnDownPressed);

	bInputBound = true;
}

void AInteractableBase::UnbindInput()
{
	if (!bInputBound) return;

	if (InputComponent)
	{
		InputComponent->ClearActionBindings();
	}
	if (CachedController)
	{
		DisableInput(CachedController);
	}
	bInputBound = false;
}

void AInteractableBase::OnInteractPressed()
{
	if (!bPlayerInRange || !CachedController) return;

	HandleInteract();
}

void AInteractableBase::OnUpPressed()
{
	if (!bPlayerInRange || !CachedController) return;
	HandleMoveUp();
}

void AInteractableBase::OnDownPressed()
{
	if (!bPlayerInRange || !CachedController) return;
	HandleMoveDown();
}

void AInteractableBase::ShowMsg(const FString& S)
{
	if (auto* PC = Cast<ASCHPlayerController>(UGameplayStatics::GetPlayerController(this,0)))
		PC->ShowPrompt(FText::FromString(S));
}

void AInteractableBase::UpdateMsg(const FString& S)
{
	if (auto* PC = Cast<ASCHPlayerController>(UGameplayStatics::GetPlayerController(this,0)))
		PC->UpdatePrompt(FText::FromString(S));
}

void AInteractableBase::HideMsg()
{
	if (auto* PC = Cast<ASCHPlayerController>(UGameplayStatics::GetPlayerController(this,0)))
		PC->HidePrompt();
}
