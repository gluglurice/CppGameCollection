#pragma once

#include <Graphic.h>

class CSolution : public CSingleton<CSolution>
{
	friend CSingleton<CSolution>;

protected:
	static map<int, pair<bool, bool>> m_key_pressed;
	static unsigned m_key_pressed_count;

	static LRESULT WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

	CSolution();

public:
	int WinRun(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nShowCmd);
};
