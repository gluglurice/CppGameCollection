#pragma once

#include "Ship.h"

class CShipManager : public CSingleton<CShipManager>
{
	friend CSingleton<CShipManager>;

protected:
	static map<CShip::EShipType, unique_ptr<CShip>> m_ship_map;

	CShipManager();

public:
	void InitAssets();

	unique_ptr<CShip> Create(const CVector3D& position, CShip::EShipCamp ship_camp, CShip::EShipType ship_type);
};
