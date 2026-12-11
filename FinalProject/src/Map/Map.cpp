#include "Map.h"

CMap::CMap() {}

CMap::CMap(const CVector3D& center, const CVector3D& position, const CVector3D& rotation, const CVector3D& scale, int width, int height, float velocity, const CActor::SpritesMap& sprites, int cur_sprite) 
	: CActor(center, position, rotation, scale, width, height, velocity, sprites, cur_sprite) {}

void CMap::SetVisible(bool is_visible)
{
	m_sprites[m_cur_sprite]->SetIsVisible(is_visible);
}

void CMap::Move(const CVector3D& offset)
{
	CActor::Move(offset);
	if (m_position.y >= m_height)
	{
		m_position.y = -m_height;
	}
}

void CMap::Update()
{
	CActor::Update();
}

void CMap::Draw()
{
	CActor::Draw();
}

void CMap::Destroy()
{
	CActor::Destroy();
}
