#pragma once

#include "Actor.h"

class CBullet : public CActor
{
public:
	enum EBulletFrom
	{
		BF_PLAYER,
		BF_ENEMY,
		BF_COUNT,
	};

	enum EBulletType
	{
		BT_SINGLE,
		BT_DOUBLE,
		BT_TRIPLE,
		BT_COUNT,
	};

GET_SET_FUN_DECLAR(EBulletFrom, m_bullet_from, BulletFrom)
GET_SET_FUN_DECLAR(EBulletType, m_bullet_type, BulletType)

public:
	CBullet();
	CBullet(const CVector3D& center, const CVector3D& position, const CVector3D& rotation, const CVector3D& scale, int width, int height, float velocity, const CActor::SpritesMap& sprites, int cur_sprite, EBulletFrom bullet_from, EBulletType bullet_type);

	bool CheckShouldDestroy();

	void Move(const CVector3D& offset) override;

	void Update() override;
	void Draw() override;

	void Destroy() override;
};
