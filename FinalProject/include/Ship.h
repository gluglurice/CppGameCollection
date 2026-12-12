#pragma once

#include "Actor.h"

class CBullet;

class CShip : public CActor
{
public:
	enum EShipCamp
	{
		SC_PLAYER,
		SC_ENEMY,
		SC_COUNT,
	};

	enum EShipType
	{
		ST_BLUE_S,
		ST_BLUE_S_GRAY,
		ST_BLUE_M,
		ST_BLUE_M_GRAY,
		ST_BLUE_L,
		ST_BLUE_L_GRAY,
		ST_GREEN_S,
		ST_GREEN_S_GRAY,
		ST_GREEN_M,
		ST_GREEN_M_GRAY,
		ST_GREEN_L,
		ST_GREEN_L_GRAY,
		ST_RED_S,
		ST_RED_S_GRAY,
		ST_RED_M,
		ST_RED_M_GRAY,
		ST_RED_L,
		ST_RED_L_GRAY,
		ST_YELLOW_S,
		ST_YELLOW_S_GRAY,
		ST_YELLOW_M,
		ST_YELLOW_M_GRAY,
		ST_YELLOW_L,
		ST_YELLOW_L_GRAY,
		ST_COUNT,
	};

	enum EBulletType
	{
		BT_SINGLE,
		BT_DOUBLE,
		BT_TRIPLE,
		BT_COUNT,
	};

GET_SET_FUN_DECLAR(EShipCamp, m_ship_camp, ShipCamp)
GET_SET_FUN_DECLAR(EShipType, m_ship_type, ShipType)
GET_SET_FUN_DECLAR(int, m_hp, HP)
GET_SET_FUN_DECLAR(int, m_max_hp, MaxHP)
GET_SET_FUN_DECLAR(int, m_mp, MP)
GET_SET_FUN_DECLAR(int, m_max_mp, MaxMP)
GET_SET_FUN_DECLAR(int, m_atk, Atk)
GET_SET_FUN_DECLAR(float, m_firing_rate, FiringRate)
GET_SET_FUN_DECLAR(int, m_def, Def)
GET_SET_FUN_DECLAR(int, m_shield, Shield)
GET_SET_FUN_DECLAR(EBulletType, m_bullet_type, BulletType)

public:
	CShip();
	CShip(const CVector3D& center, const CVector3D& position, const CVector3D& rotation, const CVector3D& scale, int width, int height, float velocity, const CActor::SpritesMap& sprites, int cur_sprite, EShipCamp ship_camp, EShipType ship_type, int hp, int max_hp, int mp, int max_mp, int atk, float firing_rate, int def, int shield, EBulletType bullet_type);

	void Move(const CVector3D& offset) override;
	void Shoot();
	void Skill();

	void Update() override;
	void Draw() override;

	void Destroy() override;
};
