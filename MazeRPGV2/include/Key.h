#pragma once

#include "Item.h"

class CKey : public CItem
{
public:
	enum KeyType
	{
		KT_BLUE,
		KT_RED,
		KT_WHITE,
		KT_YELLOW,
		KT_COUNT,
	};

	GET_SET_FUN_DECLAR(KeyType, m_key_type, KeyType)

public:
	CKey();

	CKey(CVector3D center, CVector3D position_logic, CVector3D position_render, CVector3D rotation, CVector3D scale, int tile_size, Direction direction, float velocity, State state, CActor::SpritesMap sprites, int id, Type type, string name, int hp, int mp, int atk, int def, KeyType key_type);

	~CKey();
};
