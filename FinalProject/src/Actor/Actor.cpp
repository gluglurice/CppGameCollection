#include "Actor.h"

#include "Game.h"

CActor::CActor() {}

CActor::CActor(const CVector3D& center, const CVector3D& position, const CVector3D& rotation, const CVector3D& scale, int width, int height, float velocity, int hp, int max_hp, const SpritesMap& sprites, int cur_sprite)
	: m_center(center), m_position(position), m_rotation(rotation), m_scale(scale), m_width(width), m_height(height), m_velocity(velocity), m_original_velocity(velocity), m_hp(hp), m_max_hp(max_hp), m_cur_sprite(cur_sprite)
{
	for (auto& pair : sprites)
	{
		m_sprites[pair.first] = make_unique<CSprite>(pair.second->GetImg(), pair.second->GetRowNum(), pair.second->GetColNum(), pair.second->GetCenter(), pair.second->GetPosition(), pair.second->GetRotation(), pair.second->GetScale(), pair.second->GetDirection(), pair.second->GetReadMode(), pair.second->GetPlayRow(), pair.second->GetPlayCol(), pair.second->GetFrameTerminal(), pair.second->GetCycleTerminal());
	}
	m_sprites[m_cur_sprite]->SetIsVisible(true);
	m_sprites[m_cur_sprite]->SetPosition(m_position);
}

void CActor::Move(const CVector3D& offset)
{
	m_position += offset;
	m_sprites[m_cur_sprite]->SetPosition(m_position);
}

bool CActor::DetectCollision(CActor* other)
{
	return abs(this->m_position.x - other->m_position.x) < (this->m_width + other->m_width) / 2 * 0.7f
		&& abs(this->m_position.y - other->m_position.y) < (this->m_height + other->m_height) / 2 * 0.7f;
}

void CActor::UpdateState(int state)
{
	m_sprites[m_cur_sprite]->SetIsVisible(false);
	m_cur_sprite = state;
	m_sprites[m_cur_sprite]->SetIsVisible(true);
	m_sprites[m_cur_sprite]->SetPosition(m_position);
}

void CActor::Update()
{
	m_sprites[m_cur_sprite]->Update(ONE_SEC / CGame::FPS);
}

void CActor::Draw()
{
	m_sprites[m_cur_sprite]->Draw();
}

void CActor::Destroy()
{

}

GET_SET_FUN_DEFINE(CVector3D, CActor, m_center, Center)
GET_SET_FUN_DEFINE(CVector3D, CActor, m_position, Position)
GET_SET_FUN_DEFINE(CVector3D, CActor, m_rotation, Rotation)
GET_SET_FUN_DEFINE(CVector3D, CActor, m_scale, Scale)
GET_SET_FUN_DEFINE(int, CActor, m_width, Width)
GET_SET_FUN_DEFINE(int, CActor, m_height, Height)
GET_SET_FUN_DEFINE(float, CActor, m_velocity, Velocity)
GET_SET_FUN_DEFINE(float, CActor, m_original_velocity, OriginalVelocity)
GET_SET_FUN_DEFINE(int, CActor, m_hp, HP)
GET_SET_FUN_DEFINE(int, CActor, m_max_hp, MaxHP)
CActor::SpritesMap CActor::GetSprites()
{
	CActor::SpritesMap sprites;
	for (auto& pair : m_sprites)
	{
		sprites[pair.first] = make_unique<CSprite>(pair.second->GetImg(), pair.second->GetRowNum(), pair.second->GetColNum(), pair.second->GetCenter(), pair.second->GetPosition(), pair.second->GetRotation(), pair.second->GetScale(), pair.second->GetDirection(), pair.second->GetReadMode(), pair.second->GetPlayRow(), pair.second->GetPlayCol(), pair.second->GetFrameTerminal(), pair.second->GetCycleTerminal());
	}
	return sprites;
}
GET_SET_FUN_DEFINE(int, CActor, m_cur_sprite, CurSprite)
