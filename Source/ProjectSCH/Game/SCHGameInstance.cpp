#include "SCHGameInstance.h"
#include "Character/SCHCharacter.h"
#include "Components/PointLightComponent.h"
#include "Inventory/InventoryComponent.h"
#include "Components/SpotLightComponent.h"
USCHGameInstance::USCHGameInstance()
{
	bHasSaved = false; 
}

void USCHGameInstance::SaveFromCharacter(ASCHCharacter* Character)
{
	if (!Character) return; 

	Saved.Health = Character->GetHealth(); 
	Saved.Inv = Character->GetInventorySnapshot();
	Saved.CurrentAmmo = Character->GetCurrAmmo(); 
	Saved.TotalAmmoBox = Character->TotalAmmoBox;
	Saved.bWeaponVisible = Character->GetIsEquipWeapon();
	Saved.Score = Character->Score();
	Saved.DemoKillCount = Character->AddDemoKill();
	Saved.BossKillCount = Character->AddBossKill();
	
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
	if (Character->FireFlash)
	{
		Saved.bFireFlashVisible = Character->FireFlash->IsVisible();
		Saved.FireFlashIntensity = Character->FireFlash->Intensity;
		Saved.FireFlashColor = Character->FireFlash->GetLightColor();
	}
	if (Character->HandLight)
	{
		Saved.HandLightVisible = Character->HandLight->IsVisible();
	}
	bHasSaved = true; 
}
void USCHGameInstance::LoadIntoCharacter(ASCHCharacter* Character)
{
	if (!Character || !bHasSaved) return; 

	Character->SetHealth(Saved.Health);
	Character->HighScore = Saved.Score;
	Character->DemoScore = Saved.DemoKillCount;
	Character->BossScore = Saved.BossKillCount;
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
	//여기 
	const bool bShow = Saved.bWeaponVisible; 
	Character->EquipWeaponMesh->SetVisibility(bShow);
	Character->EquipWeaponMesh->SetOnlyOwnerSee(bShow);
	Character->SkeletalComp->SetVisibility(bShow, bShow);
	Character->SkeletalComp->SetOnlyOwnerSee(bShow);
	Character->FireFlash->SetVisibility(false);

	Character->SetCurrAmmo(Saved.CurrentAmmo);
	Character->TotalAmmoBox = Saved.TotalAmmoBox;

	if (Character->InventoryComponent)
	{
		Character->InventoryComponent->Items = Saved.Inv;
	}

	if(Character->EquipWeaponMesh)
	{
		if (Character->FireFlash && Character->EquipWeaponMesh->IsVisible())
		{
			Character->FireFlash->SetIntensity(Saved.FireFlashIntensity);
			Character->FireFlash->SetLightColor(Saved.FireFlashColor, true);
			Character->FireFlash->SetVisibility(Saved.bFireFlashVisible, true);
		}
		if (Character->HandLight)
		{
			Character->HandLight->SetVisibility(Saved.HandLightVisible);
		}
	}

	Character->OnHealthChanged.Broadcast(Character->GetHealth());

	if (Character->IsValidLowLevelFast())
	{
		Character->OnHealthChangedEvent(Character->GetHealth());
	}
}
void USCHGameInstance::ClearSaved()
{
	Saved = FPlayerSnapshot{}; 
	bHasSaved = false; 
}