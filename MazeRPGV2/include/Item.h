#pragma once

#include "Actor.h"

class CItem : public CActor
{
public:
	enum Type
	{
		T_KEY,
		T_POTION,
		T_EQUIP,
		T_COUNT,
	};

GET_SET_FUN_DECLAR(int, m_id, ID)
GET_SET_FUN_DECLAR(Type, m_type, Type)
GET_SET_FUN_DECLAR(string, m_name, Name)
GET_SET_FUN_DECLAR(int, m_hp, HP)
GET_SET_FUN_DECLAR(int, m_mp, MP)
GET_SET_FUN_DECLAR(int, m_atk, Atk)
GET_SET_FUN_DECLAR(int, m_def, Def)

public:
	CItem();

	CItem(CVector3D center, CVector3D position_logic, CVector3D position_render, CVector3D rotation, CVector3D scale, int tile_size, Direction direction, float velocity, State state, CActor::SpritesMap sprites, int id, Type type, string name, int hp, int mp, int atk, int def);

	~CItem();
};
