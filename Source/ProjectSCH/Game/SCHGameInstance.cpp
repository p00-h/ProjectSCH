#include "SCHGameInstance.h"
#include "Character/SCHCharacter.h"
#include "Inventory/InventoryComponent.h"

USCHGameInstance::USCHGameInstance()
{
	bHasSaved = false; 
}

void USCHGameInstance::SaveFromCharacter(ASCHCharacter* Character)
{
	if (!Character) return; 

	Saved.Health = Character->GetHealth(); 
	Saved.Stamina = Character->GetStamina(); 
	Saved.Inv = Character->GetInventorySnapshot();
	Saved.CurrentAmmo = Character->GetCurrAmmo(); 
	Saved.TotalAmmoBox = Character->TotalAmmoBox;


	if (Character->EquipWeaponMesh)
	{
		if (USkeletalMesh* Mesh = Cast<USkeletalMesh>(Character->EquipWeaponMesh->GetSkeletalMeshAsset()))
		{
			Saved.EquippedWeaponMesh = Mesh; 
		}
		else
		{
			Saved.EquippedWeaponMesh = nullptr; 
		}
		Saved.bWeaponVisible = Character->EquipWeaponMesh->IsVisible();
	}

	if (Character->EquipWeaponMesh)
	{
		if (USkeletalMesh* Mesh = Character->EquipWeaponMesh->GetSkeletalMeshAsset())
		{
			Saved.EquippedWeaponMesh = Mesh;
		}
		else
		{
			Saved.EquippedWeaponMesh = nullptr;
		}
		Saved.bWeaponVisible = Character->EquipWeaponMesh->IsVisible();
	}
	bHasSaved = true; 
}
void USCHGameInstance::LoadIntoCharacter(ASCHCharacter* Character)
{
	if (!Character || !bHasSaved) return; 

	Character->SetHealth(Saved.Health);
	Character->SetStamina(Saved.Stamina);

	if (!Saved.EquippedWeaponMesh.IsNull() && Character->EquipWeaponMesh)
	{
		if (USkeletalMesh* Mesh = Saved.EquippedWeaponMesh.LoadSynchronous())
		{
			Character->EquipWeaponMesh->SetSkeletalMesh(Mesh);

			static const FName WeaponSocket(TEXT("WeaponSocket"));
			if (Character->SkeletalComp && Character->SkeletalComp->DoesSocketExist(WeaponSocket))
			{
				Character->EquipWeaponMesh->AttachToComponent(
					Character->SkeletalComp,
					FAttachmentTransformRules::SnapToTargetIncludingScale,
					WeaponSocket);
			}
			else if (Character->SkeletalComp)
			{

				Character->EquipWeaponMesh->AttachToComponent(
					Character->SkeletalComp,
					FAttachmentTransformRules::KeepWorldTransform);
			}
		}
	}

	if (Character->EquipWeaponMesh)
	{
		Character->EquipWeaponMesh->SetVisibility(true, true);
		Character->EquipWeaponMesh->SetOnlyOwnerSee(true);
	}

	if (Character->SkeletalComp)
	{
		Character->SkeletalComp->SetVisibility(true, true);
		Character->SkeletalComp->SetOnlyOwnerSee(true); 
	}

	Character->SetCurrAmmo(Saved.CurrentAmmo);
	Character->TotalAmmoBox = Saved.TotalAmmoBox;

	if (Character->InventoryComponent)
	{
		Character->InventoryComponent->Inventory = Saved.Inv;
	}
}
void USCHGameInstance::ClearSaved()
{
	Saved = FPlayerSnapshot{}; 
	bHasSaved = false; 
}