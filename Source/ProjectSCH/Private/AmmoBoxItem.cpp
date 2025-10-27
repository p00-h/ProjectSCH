#include "AmmoBoxItem.h"
#include "Character/SCHCharacter.h"

AAmmoBoxItem::AAmmoBoxItem()
{
	ItemType = "AmmoBox";
	MaxAmmoCount = 7; //장전 가능 총알
}

void AAmmoBoxItem::OnPickup(ASCHCharacter* Picker)
{
	if (!Picker) return; 
	//ItemCount++; => Destroy() 호출 시 ItemCount도 사라짐//
	//TotalAmmoBox.Num()   (7)= 1 (7,7)= 2 ....
	Picker->TotalAmmoBox.Add(Picker->MaxAmmoCount);
	//인벤토리 저장 
	
	//탄창 줍기 -> 월드 아이템 삭제
	DestroyItem(); 
}
