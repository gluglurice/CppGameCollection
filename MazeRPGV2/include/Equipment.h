#pragma once

#include "Item.h"

class CEquipment : public CItem
{
public:
	enum EquipType
	{
		ET_WEAPON,
		ET_SHIELD,
		ET_COUNT,
	};

	enum EquipSubType
	{
		EST_SWORD,
		EST_SHIELD,
		EST_COUNT,
	};

GET_SET_FUN_DECLAR(EquipType, m_equip_type, EquipType)
GET_SET_FUN_DECLAR(EquipSubType, m_equip_sub_type, EquipSubType)

public:
	CEquipment();

	CEquipment(CVector3D center, CVector3D position_logic, CVector3D position_render, CVector3D rotation, CVector3D scale, int tile_size, Direction direction, float velocity, State state, CActor::SpritesMap sprites, Type type, EquipType equip_type, EquipSubType equip_sub_type);

	~CEquipment();
};
