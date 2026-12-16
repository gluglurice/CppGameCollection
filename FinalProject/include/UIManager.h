#pragma once

#include <Utils.h>
#include <Graphic.h>

class CUIManager : public CSingleton<CUIManager>
{
	friend class CSingleton<CUIManager>;

public:
	enum EUIType
	{
		UIT_MENU,
		UIT_GAME_OVER,
		UIT_SCORE,
		UIT_BEST,
		UIT_POWER_0,
		UIT_POWER_1,
		UIT_POWER_2,
		UIT_POWER_3,
		UIT_COUNT,
	};

protected:
	map<EUIType, Image> m_ui_images;

GET_SET_FUN_DECLAR(int, m_best_score, BestScore);

	CUIManager();

public:
	void DrawMenu();
	void DrawGameOver();
	void DrawScore(int score);
	void DrawPower(int power_level);
};
