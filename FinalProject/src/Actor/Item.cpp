#include "Item.h"

#include "SFXManager.h"
#include "VFXManager.h"

CItem::CItem() {}

CItem::CItem(const CVector3D& center, const CVector3D& position, const CVector3D& rotation, const CVector3D& scale, int width, int height, float velocity, int hp, int max_hp, const CActor::SpritesMap& sprites, int cur_sprite, const EItemType& item_type)
	: CActor(center, position, rotation, scale, width, height, velocity, hp, max_hp, sprites, cur_sprite), m_item_type(item_type) {}

void CItem::Destroy()
{
	switch (m_item_type)
	{
	case IT_POWER:
		CSFXManager::GetInstance()->Play(CSFXManager::SFXT_COLLECT_POWER, false);
		break;
	}
}

GET_SET_FUN_DEFINE(CItem::EItemType, CItem, m_item_type, ItemType)
