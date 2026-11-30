#pragma once

#include <Singleton.h>

#include "Item.h"

class CItemFC : public CSingleton<CItemFC>
{
	friend CSingleton<CItemFC>;

protected:
	map<int, CItem*> m_item_map;

	CItemFC();

public:
	~CItemFC();

	CItem* CreateItem(CVector3D position_logic, int id);
};
