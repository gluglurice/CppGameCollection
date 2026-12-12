#pragma once

#include "Ship.h"

class CShipManager : public CSingleton<CShipManager>
{
	friend CSingleton<CShipManager>;

protected:
	static map<CShip::EShipType, unique_ptr<CShip>> m_ship_map;

	vector<int> m_pool_sizes;
	vector<vector<unique_ptr<CShip>>> m_pools;
	vector<list<CShip*>> m_active;
	vector<list<CShip*>> m_inactive;

	CShipManager();

	void Expand(int new_pool_size, CShip::EShipType ship_type);
	void ExpandAll(int new_pool_size);

public:
	void InitAssets();
	void InitPool();

	unique_ptr<CShip> CreateShip(const CVector3D& position, CShip::EShipCamp ship_camp, CShip::EShipType ship_type);
	void CreateObstacles(const CVector3D& position, CShip::EShipCamp ship_camp, CShip::EShipType ship_type);

	void Update();
	void Draw();
};
