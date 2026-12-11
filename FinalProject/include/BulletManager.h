#pragma once

#include "Bullet.h"

class CBulletManager : public CSingleton<CBulletManager>
{
	friend CSingleton<CBulletManager>;

protected:
	static map<CBullet::EBulletType, shared_ptr<CBullet>> m_bullet_map;

	vector<int> m_pool_sizes;
	vector<vector<shared_ptr<CBullet>>> m_pools;
	vector<list<shared_ptr<CBullet>>> m_active;
	vector<list<shared_ptr<CBullet>>> m_inactive;

	CBulletManager();

	void Expand(int new_pool_size, CBullet::EBulletType bullet_type);
	void ExpandAll(int new_pool_size);
	bool CheckShouldDestroy(CBullet* bullet);

public:
	void InitAssets();
	void InitPool();

	shared_ptr<CBullet> Create(const CVector3D& position, CBullet::EBulletFrom bullet_from, CBullet::EBulletType bullet_type);
	void Update();
	void Draw();
	list<shared_ptr<CBullet>>::iterator Destroy(list<shared_ptr<CBullet>>::iterator it);
};
