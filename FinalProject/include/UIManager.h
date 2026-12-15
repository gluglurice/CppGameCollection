#pragma once

#include <Graphic.h>

class CUIManager : public CSingleton<CUIManager>
{
	friend class CSingleton<CUIManager>;

protected:
	Image m_score_img;
	Image m_best_img;
	int m_best_score;

	CUIManager();

public:
	void DrawScore(int score);
};
