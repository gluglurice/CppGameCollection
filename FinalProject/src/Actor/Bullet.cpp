#include "Bullet.h"

#include "Game.h"
#include "BulletManager.h"
#include "SFXManager.h"
#include "VFXManager.h"

CBullet::CBullet() {}

CBullet::CBullet(const CVector3D& center, const CVector3D& position, const CVector3D& rotation, const CVector3D& scale, int width, int height, float velocity, int hp, int max_hp, const CActor::SpritesMap& sprites, int cur_sprite, EBulletFrom bullet_from, EBulletType bullet_type, int atk)
	: CActor(center, position, rotation, scale, width, height, velocity, hp, max_hp, sprites, cur_sprite), m_bullet_from(bullet_from), m_bullet_type(bullet_type), m_atk(atk) {}

void CBullet::Destroy()
{
	CSFXManager::GetInstance()->Play(CSFXManager::SFXT_HIT, false);
	CVFXManager::GetInstance()->Create(m_position, CVFX::VFXT_HIT, 0.0f, CSprite::PS_ONCE_DISAPPEAR);
}

GET_SET_FUN_DEFINE(CBullet::EBulletFrom, CBullet, m_bullet_from, BulletFrom)
GET_SET_FUN_DEFINE(CBullet::EBulletType, CBullet, m_bullet_type, BulletType)
GET_SET_FUN_DEFINE(int, CBullet, m_atk, Atk)
