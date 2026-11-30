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

GET_SET_FUN_DECLAR(EquipType, m_equip_type, EquipType)

public:
	CEquipment();

	CEquipment(CVector3D center, CVector3D position_logic, CVector3D position_render, CVector3D rotation, CVector3D scale, int tile_size, Direction direction, float velocity, State state, CActor::SpritesMap sprites, int id, Type type, string name, int hp, int mp, int atk, int def, EquipType equip_type);

	~CEquipment();
};
