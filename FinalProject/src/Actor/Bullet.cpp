#include "Bullet.h"

#include "Game.h"
#include "BulletManager.h"

CBullet::CBullet() {}

CBullet::CBullet(const CVector3D& center, const CVector3D& position, const CVector3D& rotation, const CVector3D& scale, int width, int height, float velocity, const CActor::SpritesMap& sprites, int cur_sprite, EBulletFrom bullet_from, EBulletType bullet_type)
	: CActor(center, position, rotation, scale, width, height, velocity, sprites, cur_sprite), m_bullet_from(bullet_from), m_bullet_type(bullet_type) {}

bool CBullet::CheckShouldDestroy()
{
	if (m_position.x <= 0 || m_position.x >= CGame::GRAPH_WIDTH
		|| m_position.y <= 0 || m_position.y >= CGame::GRAPH_HEIGHT)
	{
		return true;
	}
	return false;
}

void CBullet::Move(const CVector3D& offset)
{
	CActor::Move(offset);
}

void CBullet::Update()
{
	CActor::Update();
}

void CBullet::Draw()
{
	CActor::Draw();
}

void CBullet::Destroy()
{
	CActor::Destroy();
}

GET_SET_FUN_DEFINE(CBullet::EBulletFrom, CBullet, m_bullet_from, BulletFrom)
GET_SET_FUN_DEFINE(CBullet::EBulletType, CBullet, m_bullet_type, BulletType)
