#pragma once

#include <Utils.h>
#include <Sprite.h>
#include <Graphic.h>
#include <Vector3D.h>

class CActor
{
public:
	using SpritesMap = map<int, unique_ptr<CSprite>>;

GET_SET_FUN_DECLAR(CVector3D, m_center, Center)
GET_SET_FUN_DECLAR(CVector3D, m_position, Position)
GET_SET_FUN_DECLAR(CVector3D, m_rotation, Rotation)
GET_SET_FUN_DECLAR(CVector3D, m_scale, Scale)
GET_SET_FUN_DECLAR(int, m_width, Width)
GET_SET_FUN_DECLAR(int, m_height, Height)
GET_SET_FUN_DECLAR(float, m_velocity, Velocity)
GET_SET_FUN_DECLAR(float, m_original_velocity, OriginalVelocity)
GET_SET_FUN_DECLAR(int, m_hp, HP)
GET_SET_FUN_DECLAR(int, m_max_hp, MaxHP)
protected:
	SpritesMap m_sprites;
public:
	SpritesMap GetSprites();
GET_SET_FUN_DECLAR(int, m_cur_sprite, CurSprite)

public:
	CActor();
	CActor(const CVector3D& center, const CVector3D& position, const CVector3D& rotation, const CVector3D& scale, int width, int height, float velocity, int hp, int max_hp, const SpritesMap& sprites, int cur_sprite);
	
	virtual void Move(const CVector3D& offset);
	virtual bool DetectCollision(CActor* other);

	virtual void UpdateState(int state);
	virtual void Update();
	virtual void Draw();

	virtual void Destroy();
};
