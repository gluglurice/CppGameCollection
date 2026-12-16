#pragma once

#include "Ship.h"

class CShipManager : public CSingleton<CShipManager>
{
	friend CSingleton<CShipManager>;

protected:
	static map<CShip::EShipType, unique_ptr<CShip>> m_ship_map;

	vector<CShip*> m_operable_ships;

	CShipManager();

public:
	void InitAssets();

	unique_ptr<CShip> Create(const CVector3D& position, CShip::EShipCamp ship_camp, CShip::EShipType ship_type);
	unique_ptr<CShip> CreateOperableShip(const CVector3D& position, int ship_index);

	int GetOperableShipCount();
};
