#pragma once

#include "Actor.h"

class CItem : public CActor
{
public:
	enum EItemType
	{
		IT_POWER,
		IT_COUNT,
	};

GET_SET_FUN_DECLAR(EItemType, m_item_type, ItemType)

public:
	CItem();
	CItem(const CVector3D& center, const CVector3D& position, const CVector3D& rotation, const CVector3D& scale, int width, int height, float velocity, int hp, int max_hp, const CActor::SpritesMap& sprites, int cur_sprite, const EItemType& item_type);

	void Destroy() override;
};
