#pragma once

#include "Actor.h"

class CItem : public CActor
{
public:
	enum EItemType
	{
		IT_HEALTH,
		IT_POWER,
		IT_SHIELD,
		IT_COUNT,
	};

GET_SET_FUN_DECLAR(EItemType, m_item_type, ItemType)

public:
	CItem();
	CItem(const CVector3D& center, const CVector3D& position, const CVector3D& rotation, const CVector3D& scale, int width, int height, float velocity, const CActor::SpritesMap& sprites, int cur_sprite, const EItemType& item_type);

	void Move(const CVector3D& offset) override;
	void Update() override;
	void Draw() override;
	void Destroy() override;
};
