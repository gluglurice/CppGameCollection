#pragma once

#include "Bullet.h"

class CBulletManager : public CSingleton<CBulletManager>
{
	friend CSingleton<CBulletManager>;

protected:
	static map<CBullet::EBulletType, unique_ptr<CBullet>> m_bullet_map;

	/* 子弹对象池 */
	vector<int> m_pool_sizes;
	vector<vector<unique_ptr<CBullet>>> m_pools;
	vector<list<CBullet*>> m_active;
	vector<list<CBullet*>> m_inactive;

	CBulletManager();

	void Expand(int new_pool_size, CBullet::EBulletType bullet_type);
	void ExpandAll(int new_pool_size);

	bool CheckShouldDestroy(CBullet* bullet);

public:
	void InitAssets();
	void InitPool();

	void Create(const CVector3D& position, CBullet::EBulletFrom bullet_from, CBullet::EBulletType bullet_type);

	void Update();
	void Draw();
};
