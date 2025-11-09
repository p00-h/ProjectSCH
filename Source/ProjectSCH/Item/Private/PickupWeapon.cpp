#include "Item/Public/PickupWeapon.h"
#include "Components/SphereComponent.h"
#include "Controller/SCHPlayerController.h"
#include "Components/SkeletalMeshComponent.h"
#include "Character/SCHCharacter.h"
#include "Components/SpotLightComponent.h"
#include "Blueprint/UserWidget.h"

#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"

APickupWeapon::APickupWeapon()
{
	SkeletalMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMesh"));
	SkeletalMesh->SetupAttachment(RootComponent);

	MAG = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MAG"));
	MAG->SetupAttachment(SkeletalMesh, TEXT("MAG"));
	MAG->SetCastShadow(false); // 그림자

	ItemID = "Pistol";

}


void APickupWeapon::OnPickup(ASCHCharacter* Picker)
{
	if (!Picker) return;

	DestroyItem();

	if (auto* PC = Cast<ASCHPlayerController>(UGameplayStatics::GetPlayerController(this,0)))
	{
		PC->AddItemMessage(FText::FromString(TEXT("Weapon +1")));
	}

	if (auto* PC = Cast<ASCHPlayerController>(UGameplayStatics::GetPlayerController(this,0)))
	{
		PC->ShowToast(FText::FromString(TEXT("press q")),1.5f);
	}

}

