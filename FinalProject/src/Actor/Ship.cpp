#include "Ship.h"

#include "Game.h"
#include "ShipManager.h"
#include "BulletManager.h"
#include "ItemManager.h"
#include "SFXManager.h"
#include "VFXManager.h"

CShip::CShip() {}

CShip::CShip(const CVector3D& center, const CVector3D& position, const CVector3D& rotation, const CVector3D& scale, int width, int height, float velocity, int hp, int max_hp, const CActor::SpritesMap& sprites, int cur_sprite, EShipCamp ship_camp, EShipType ship_type, int mp, int max_mp, int atk, float firing_rate, int def, int shield, EBulletType bullet_type)
	: CActor(center, position, rotation, scale, width, height, velocity, hp, max_hp, sprites, cur_sprite), m_ship_camp(ship_camp), m_ship_type(ship_type), m_mp(mp), m_max_mp(max_mp), m_atk(atk), m_firing_rate(firing_rate), m_def(def), m_shield(shield), m_bullet_type(bullet_type) {}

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
	CBulletManager::GetInstance()->Create(bullet_position, static_cast<CBullet::EBulletFrom>(m_ship_camp), static_cast<CBullet::EBulletType>(m_bullet_type), m_atk);
	CSFXManager::GetInstance()->Play(CSFXManager::SFXT_SHOOT, false);
}

void CShip::Skill()
{

}

void CShip::TakeDamage(int damage)
{
	if (m_shield > 0)
	{
		return;
	}
	else
	{
		m_hp = damage > m_hp ? 0 : m_hp - damage;
	}
}

void CShip::TakeItem(CItem* item)
{
	switch (item->GetItemType())
	{
	case CItem::IT_POWER:
		if (m_mp >= m_max_mp)
		{
			return;
		}
		m_mp += 34;
		m_mp = m_mp > m_max_mp ? m_max_mp : m_mp;

		if (m_mp >= m_max_mp)
		{
			m_shield = 1;
		}

		break;
	default:
		break;
	}
}

void CShip::Destroy()
{
	CSFXManager::GetInstance()->Play(CSFXManager::SFXT_EXPLODE, false);
	CVFXManager::GetInstance()->Create(m_position, CVFX::VFXT_EXPLODE, m_velocity, CSprite::PS_ONCE_DISAPPEAR);
}

GET_SET_FUN_DEFINE(CShip::EShipCamp, CShip, m_ship_camp, ShipCamp)
GET_SET_FUN_DEFINE(CShip::EShipType, CShip, m_ship_type, ShipType)
GET_SET_FUN_DEFINE(int, CShip, m_mp, MP)
GET_SET_FUN_DEFINE(int, CShip, m_max_mp, MaxMP)
GET_SET_FUN_DEFINE(int, CShip, m_atk, Atk)
GET_SET_FUN_DEFINE(float, CShip, m_firing_rate, FiringRate)
GET_SET_FUN_DEFINE(int, CShip, m_def, Def)
GET_SET_FUN_DEFINE(int, CShip, m_shield, Shield)
GET_SET_FUN_DEFINE(CShip::EBulletType, CShip, m_bullet_type, BulletType)
