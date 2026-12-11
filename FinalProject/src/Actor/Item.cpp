#include "Item.h"

CItem::CItem() {}

CItem::CItem(const CVector3D& center, const CVector3D& position, const CVector3D& rotation, const CVector3D& scale, int width, int height, float velocity, const CActor::SpritesMap& sprites, int cur_sprite, const EItemType& item_type)
	: CActor(center, position, rotation, scale, width, height, velocity, sprites, cur_sprite), m_item_type(item_type) {}

void CItem::Move(const CVector3D& offset)
{
	CActor::Move(offset);
}

void CItem::Update()
{
	CActor::Update();
}

void CItem::Draw()
{
	CActor::Draw();
}

void CItem::Destroy()
{
	CActor::Destroy();
}

GET_SET_FUN_DEFINE(CItem::EItemType, CItem, m_item_type, ItemType)
