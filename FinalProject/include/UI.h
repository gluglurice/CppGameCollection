#pragma once

#include <Graphic.h>

class CUI : public CSingleton<CUI>
{
	friend class CSingleton<CUI>;

protected:
	Image m_score_img;
	Image m_best_img;

	CUI();

public:
	void DrawScore(int score, int best);
};
