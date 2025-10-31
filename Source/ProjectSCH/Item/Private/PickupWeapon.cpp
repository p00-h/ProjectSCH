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

	ItemType = "Pistol";

}


void APickupWeapon::OnPickup(ASCHCharacter* Picker)
{
	//BaseItem - OnItemBeginOverlap���� ĳ���� �ּҰ� ���ڷ� ���޵� ���� 
	UAnimInstance* AnimInstance = Picker->EquipWeaponMesh->GetAnimInstance();
	UAnimInstance* PickUpWeapon = Picker->SkeletalComp->GetAnimInstance();

	if (!Picker || !AnimInstance) return;
	//�� ���� 

	if (AnimInstance)
	{
		
		//EquipWeapon Mesh ��Ÿ��  
		Picker->EquipWeaponMesh->SetVisibility(true);
		Picker->PistolLightMesh->SetVisibility(true);
		Picker->SkeletalComp->SetVisibility(true);
		Picker->HandLight->SetVisibility(true);
		Picker->MAG->SetVisibility(true);
		Picker->MAG_C->SetVisibility(true);
		Picker->HandLight->SetVisibility(true);
		
	}
	if (PickUpWeapon && P_RaiseMontage)
	{
		// 무기 픽업 몽타주 재생
		PickUpWeapon->Montage_Play(P_RaiseMontage);
		UE_LOG(LogTemp, Warning, TEXT("총 주워썽!"));
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("힣.. 총이 안보인다"));
	}
	//���忡�� WeaponActor ����� 
	if (Picker->InteractionWidget)
	{
		Picker->InteractionWidget->SetVisibility(ESlateVisibility::Hidden);
	}
	DestroyItem(); 
}

