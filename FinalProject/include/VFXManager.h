#pragma once

#include "VFX.h"

class CVFXManager : public CSingleton<CVFXManager>
{
	friend CSingleton<CVFXManager>;

protected:
	static map<CVFX::EVFXType, unique_ptr<CVFX>> m_vfx_map;

	/* VFX对象池 */
	vector<int> m_pool_sizes;
	vector<vector<unique_ptr<CVFX>>> m_pools;
	vector<list<CVFX*>> m_active;
	vector<list<CVFX*>> m_inactive;

	CVFXManager();

	void Expand(int new_pool_size, CVFX::EVFXType vfx_type);
	void ExpandAll(int new_pool_size);

public:
	void InitAssets();
	void InitPool();

	void Create(const CVector3D& position, CVFX::EVFXType vfx_type, float velocity = -1.0f, CSprite::PlayState play_state = CSprite::PS_ONCE_DISAPPEAR);
	void Destroy(CVFX::EVFXType vfx_type);

	void Update();
	void Draw();
};
