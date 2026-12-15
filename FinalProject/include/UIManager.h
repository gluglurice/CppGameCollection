#pragma once

#include <Utils.h>
#include <Graphic.h>

class CUIManager : public CSingleton<CUIManager>
{
	friend class CSingleton<CUIManager>;

protected:
	Image m_score_img;
	Image m_best_img;
	Image m_game_over_img;

GET_SET_FUN_DECLAR(int, m_best_score, BestScore);

	CUIManager();

public:
	void DrawScore(int score);
	void DrawGameOver();
};
