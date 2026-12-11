#pragma once

#include <Graphic.h>

#include "Ship.h"
#include "Map.h"

#define GAME_INI_PATH "config/game_ini.xml"
#define PI 3.1415926
#define ONE_SEC 1000

class CGame : public CSingleton<CGame>
{
	friend CSingleton<CGame>;

public:
	static unsigned GRAPH_WIDTH;
	static unsigned GRAPH_HEIGHT;
	static unsigned FPS;
	static float DELTA_TIME;
	static float SCALE;

protected:
	static map<WPARAM, bool> m_key_pressed;
	static unsigned m_tick_ship_shoot;
	static unsigned m_tick_bullet_move;

	static LRESULT WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

	MSG m_msg;
	bool m_is_game_quit;
	int level;
	vector<unique_ptr<CMap>> m_map;
	unique_ptr<CShip> m_ship;

	CGame();

public:
	void CheckMessage();
	void ListenShipMoveEvent();
	void Update();
	void Draw();
	int WinRun(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nShowCmd);
};
