#include "Item/Public/PickupWeapon.h"
#include "Components/SphereComponent.h"
#include "Controller/SCHPlayerController.h"
#include "Components/SkeletalMeshComponent.h"
#include "Character/SCHCharacter.h"
#include "Components/SpotLightComponent.h"
#include "Blueprint/UserWidget.h"

#include "TimerManager.h"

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
}

