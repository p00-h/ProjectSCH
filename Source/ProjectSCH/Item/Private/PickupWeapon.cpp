#include "Item/Public/PickupWeapon.h"
#include "Components/SphereComponent.h"
#include "Controller/SCHPlayerController.h"
#include "Character/SCHCharacter.h"
#include "Components/SpotLightComponent.h"
#include "Blueprint/UserWidget.h"

APickupWeapon::APickupWeapon()
{
	SkeletalMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMesh"));
	SkeletalMesh->SetupAttachment(RootComponent);

	ItemType = "Pistol";
}


void APickupWeapon::OnPickup(ASCHCharacter* Picker)
{
	//BaseItem - OnItemBeginOverlap에서 캐릭터 주소가 인자로 전달된 상태 
	UAnimInstance* AnimInstance = Picker->SkeletalComp->GetAnimInstance();

	if (!Picker || !AnimInstance) return;

	if (AnimInstance)
	{
		//EquipWeapon Mesh 나타남  
		Picker->EquipWeaponMesh->SetVisibility(true);
		Picker->PistolLightMesh->SetVisibility(true);
		Picker->SkeletalComp->SetVisibility(true);
		AnimInstance->Montage_Play(P_RaiseMontage);
	}
	if (Picker->InteractionWidget)
	{
		Picker->InteractionWidget->SetVisibility(ESlateVisibility::Hidden);
	}
	DestroyItem(); 
}
