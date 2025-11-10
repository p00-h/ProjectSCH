#include "Item/Public/AmmoBoxItem.h"
#include "Character/SCHCharacter.h"
#include "Controller/SCHPlayerController.h"
#include "Kismet/GameplayStatics.h"

AAmmoBoxItem::AAmmoBoxItem()
{
	ItemID = "AmmoBox";
}

void AAmmoBoxItem::OnPickup(ASCHCharacter* Picker)
{
	if (!Picker) return; 
	//ItemCount++; => Destroy() ȣ�� �� ItemCount�� �����//
	//TotalAmmoBox.Num()   (7)= 1 (7,7)= 2 ....
	Picker->TotalAmmoBox.Add(Picker->MaxAmmoCount);
	
	//źâ �ݱ� -> ���� ������ ����
	DestroyItem();

	if (auto* PC = Cast<ASCHPlayerController>(UGameplayStatics::GetPlayerController(this,0)))
	{
		PC->AddItemMessage(FText::FromString(TEXT("AmmoBox +1")));
	}
}
