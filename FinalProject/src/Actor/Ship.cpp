#include "Ship.h"

#include "Game.h"
#include "ShipManager.h"
#include "Bullet.h"
#include "BulletManager.h"

CShip::CShip() {}

CShip::CShip(const CVector3D& center, const CVector3D& position, const CVector3D& rotation, const CVector3D& scale, int width, int height, float velocity, const CActor::SpritesMap& sprites, int cur_sprite, EShipCamp ship_camp, EShipType ship_type, int hp, int max_hp, int mp, int max_mp, int atk, float firing_rate, int def, int shield, EBulletType bullet_type)
	: CActor(center, position, rotation, scale, width, height, velocity, sprites, cur_sprite), m_ship_camp(ship_camp), m_ship_type(ship_type), m_hp(hp), m_max_hp(max_hp), m_mp(mp), m_max_mp(max_mp), m_atk(atk), m_firing_rate(firing_rate), m_def(def), m_shield(shield), m_bullet_type(bullet_type) {}

void CShip::Move(const CVector3D& offset)
{
	if (m_ship_camp == SC_PLAYER)
	{
		CVector3D new_position = m_position + offset;
		if (new_position.x - m_center.x < 0 || new_position.x + m_center.x > CGame::GRAPH_WIDTH || new_position.y - m_center.y < 0 || new_position.y + m_center.y > CGame::GRAPH_HEIGHT)
		{
			return;
		}
	}
	CActor::Move(offset);
}

void CShip::Shoot()
{
	CVector3D bullet_position = m_position - CVector3D(0, m_center.y, 0);
	CBulletManager::GetInstance()->Create(bullet_position, static_cast<CBullet::EBulletFrom>(m_ship_camp), static_cast<CBullet::EBulletType>(m_bullet_type));
}

void CShip::Skill()
{

}

void CShip::Update()
{
	CActor::Update();
}

void CShip::Draw()
{
	CActor::Draw();
}

void CShip::Destroy()
{
	CActor::Destroy();
}

GET_SET_FUN_DEFINE(CShip::EShipCamp, CShip, m_ship_camp, ShipCamp)
GET_SET_FUN_DEFINE(CShip::EShipType, CShip, m_ship_type, ShipType)
GET_SET_FUN_DEFINE(int, CShip, m_hp, HP)
GET_SET_FUN_DEFINE(int, CShip, m_max_hp, MaxHP)
GET_SET_FUN_DEFINE(int, CShip, m_mp, MP)
GET_SET_FUN_DEFINE(int, CShip, m_max_mp, MaxMP)
GET_SET_FUN_DEFINE(int, CShip, m_atk, Atk)
GET_SET_FUN_DEFINE(float, CShip, m_firing_rate, FiringRate)
GET_SET_FUN_DEFINE(int, CShip, m_def, Def)
GET_SET_FUN_DEFINE(int, CShip, m_shield, Shield)
GET_SET_FUN_DEFINE(CShip::EBulletType, CShip, m_bullet_type, BulletType)
