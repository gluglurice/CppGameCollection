#pragma once

#include <Graphic.h>

class CUI : public CSingleton<CUI>
{
	friend class CSingleton<CUI>;

protected:
	CUI();

public:
	void DrawScore(int score);
};
