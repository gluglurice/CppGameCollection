#pragma once

#include <Graphic.h>

class CShip;

class CUI : public CSingleton<CUI>
{
	friend class CSingleton<CUI>;

protected:
	CUI();

public:
	~CUI();

	void DrawShipAttributes(CShip* ship);
};
