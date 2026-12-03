#pragma once

#include <Graphic.h>

# define GAME_INI_PATH "config/game_ini.xml"

class CShip;

class CGame : public CSingleton<CGame>
{
	friend CSingleton<CGame>;

public:
	static unsigned GRAPH_WIDTH;
	static unsigned GRAPH_HEIGHT;
	static unsigned FPS;

protected:
	static map<int, bool> m_key_pressed;
	static int m_moving_key_pressed_count;

	static LRESULT WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

	MSG m_msg;
	bool m_is_game_quit;
	Image m_background;
	CShip* m_ship;

	CGame();

public:
	~CGame();

	void CheckMessage();

	void Draw();

	int WinRun(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nShowCmd);
};
