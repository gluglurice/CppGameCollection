#pragma once

#include "Item.h"

class CDrug : public CItem
{
public:
	enum DrugType
	{
		DT_HEAL,
		DT_MANA,
		DT_BUFF_ATK,
		DT_BUFF_DEF,
		DT_COUNT,
	};

GET_SET_FUN_DECLAR(DrugType, m_drug_type, DrugType)

public:
	CDrug();

	CDrug(CVector3D center, CVector3D position_logic, CVector3D position_render, CVector3D rotation, CVector3D scale, int tile_size, Direction direction, float velocity, State state, CActor::SpritesMap sprites, DrugType drug_type);

	~CDrug();
};
