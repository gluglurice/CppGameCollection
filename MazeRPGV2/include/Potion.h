#pragma once

#include "Item.h"

class CPotion : public CItem
{
public:
	enum PotionType
	{
		PT_HEAL,
		PT_MANA,
		PT_BUFF_ATK,
		PT_BUFF_DEF,
		PT_COUNT,
	};

GET_SET_FUN_DECLAR(PotionType, m_potion_type, PotionType)

public:
	CPotion();

	CPotion(CVector3D center, CVector3D position_logic, CVector3D position_render, CVector3D rotation, CVector3D scale, int tile_size, Direction direction, float velocity, State state, CActor::SpritesMap sprites, int id, Type type, string name, int hp, int mp, int atk, int def, PotionType drug_type);

	~CPotion();
};
