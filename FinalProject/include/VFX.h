#pragma once

#include "Actor.h"

class CVFX : public CActor
{
public:
	enum EVFXType
	{
		VFXT_HIT,
		VFXT_EXPLODE,
		VFXT_FEVER,
		VFXT_COUNT,
	};

GET_SET_FUN_DECLAR(EVFXType, m_vfx_type, VFXType)

public:
	CVFX();
	CVFX(const CVector3D& center, const CVector3D& position, const CVector3D& rotation, const CVector3D& scale, int width, int height, float velocity, int hp, int max_hp, const CActor::SpritesMap& sprites, int cur_sprite, EVFXType vfx_type);

	void UpdateState(int state, CSprite::PlayState play_state = CSprite::PS_ONCE_DISAPPEAR);
	CSprite::PlayState GetPlayState();
};
