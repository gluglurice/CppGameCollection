#include "VFX.h"

CVFX::CVFX() {}

CVFX::CVFX(const CVector3D& center, const CVector3D& position, const CVector3D& rotation, const CVector3D& scale, int width, int height, float velocity, int hp, int max_hp, const CActor::SpritesMap& sprites, int cur_sprite, EVFXType vfx_type)
	: CActor(center, position, rotation, scale, width, height, velocity, hp, max_hp, sprites, cur_sprite), m_vfx_type(vfx_type) {}

GET_SET_FUN_DEFINE(CVFX::EVFXType, CVFX, m_vfx_type, VFXType)

void CVFX::UpdateState(int state, CSprite::PlayState play_state)
{
	CActor::UpdateState(state);
	m_sprites[m_cur_sprite]->SetPlayState(play_state);
}

CSprite::PlayState CVFX::GetPlayState()
{
	return m_sprites[m_cur_sprite]->GetPlayState();
}
