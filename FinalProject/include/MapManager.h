#pragma once

#include "Map.h"

class CMapManager : public CSingleton<CMapManager>
{
	friend CSingleton<CMapManager>;

protected:
	static vector<shared_ptr<CMap>> m_maps;

	CMapManager();

public:
	void InitAssets();

	unique_ptr<CMap> GetMap(int level);
};
