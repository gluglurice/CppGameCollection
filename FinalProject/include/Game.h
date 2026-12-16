#pragma once

#include <Graphic.h>

#include "Map.h"
#include "Ship.h"
#include "Item.h"

#define GAME_INI_PATH "config/game_ini.xml"
#define PI 3.1415926f
#define ONE_SEC 1000.0f

class CGame : public CSingleton<CGame>
{
	friend CSingleton<CGame>;

public:
	static int GRAPH_WIDTH;
	static int GRAPH_HEIGHT;
	static int FPS;
	static float SCALE;

	enum EGameState
	{
		GS_MENU,
		GS_PLAYING,
		GS_FEVER,
		GS_PAUSE,
		GS_GAME_OVER,
		GS_QUIT,
	};

protected:
	static map<WPARAM, vector<bool>> m_key_pressed;
	static unsigned m_tick_update;
	static unsigned m_tick_ship_shoot;
	static unsigned m_tick_fever;
	static float m_fever_time;
	static float m_fever_velocity_times;
	static int m_ship_index;

	static LRESULT WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

	EGameState m_game_state;
	MSG m_msg;
	int m_level;
	int m_score;
	vector<unique_ptr<CMap>> m_concat_map;
	unique_ptr<CShip> m_ship;

	CGame();

public:
	void CheckMessage();
	void ListenMenuEvent();
	void ListenShipMoveEvent();
	void ListenRestartEvent();

	void Menu();
	void Start();
	void SaveBestScore();

	void Update();
	void Draw();

	void Destroy();

	float GetFeverVelocityTimes();
	CShip* GetShip();

	int WinRun(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nShowCmd);
};
