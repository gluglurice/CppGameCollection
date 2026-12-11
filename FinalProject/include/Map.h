#pragma once

#include "Actor.h"

class CMap : public CActor
{
public:
	CMap();
	CMap(const CVector3D& center, const CVector3D& position, const CVector3D& rotation, const CVector3D& scale, int width, int height, float velocity, const CActor::SpritesMap& sprites, int cur_sprite);

	void SetVisible(bool is_visible);
	
	void Move(const CVector3D& offset) override;

	void Update() override;
	void Draw() override;

	void Destroy() override;
};
