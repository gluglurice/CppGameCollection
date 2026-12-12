#pragma once

#include "Map.h"

class CMapManager : public CSingleton<CMapManager>
{
	friend CSingleton<CMapManager>;

protected:
	static vector<unique_ptr<CMap>> m_maps;

	CMapManager();

public:
	void InitAssets();

	vector<unique_ptr<CMap>> GetConcatMap(int level);
};
