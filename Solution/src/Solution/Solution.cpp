#include "Solution.h"

#include <soloud.h>
#include <soloud_wav.h>
#include <soloud_thread.h>

map<int, pair<bool, bool>> CSolution::m_key_pressed = {
	{ 'W', make_pair(false, false) },
	{ 'A', make_pair(false, false) },
	{ 'S', make_pair(false, false) },
	{ 'D', make_pair(false, false) },
};

unsigned CSolution::m_key_pressed_count = 0;

LRESULT CSolution::WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch (msg)
	{
	case WM_KEYDOWN:
		m_key_pressed[wParam].first = true;
		break;
	case WM_KEYUP:
		m_key_pressed[wParam].first = false;
		m_key_pressed[wParam].second = false;
		m_key_pressed_count = m_key_pressed_count > 0 ? m_key_pressed_count - 1 : 0;
		break;
	case WM_DESTROY:
		PostQuitMessage(0);
		break;
	}
	return DefWindowProc(hwnd, msg, wParam, lParam);
}

CSolution::CSolution() : CSingleton<CSolution>() {}

int CSolution::WinRun(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nShowCmd)
{
	auto hwnd = CGraphic::GetInstance()->InitWindow(&CSolution::WndProc, 275 * 2, 207 * 2);
	CGraphic::GetInstance()->InitDX(hwnd);

	SoLoud::Soloud soloud;
	SoLoud::Wav sample;
	soloud.init();
	sample.load("assets/audio/bg/SuperBit.ogg");
	soloud.play(sample);
	while (soloud.getActiveVoiceCount() > 0)
	{
		SoLoud::Thread::sleep(100);
	}

	return 0;
}
