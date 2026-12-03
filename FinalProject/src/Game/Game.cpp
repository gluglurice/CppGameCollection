#include "Game.h"

#include "Actor.h"
#include "Ship.h"
#include "ShipFC.h"
#include "NormalBullet.h"
#include "NormalBulletFC.h"
#include "Bomb.h"
#include "Item.h"

#define PI 3.1415926
#define ONE_SEC 1000

unsigned CGame::GRAPH_WIDTH;
unsigned CGame::GRAPH_HEIGHT;
unsigned CGame::FPS;

map<int, bool> CGame::m_key_pressed = {
	{ 'W', false },
	{ 'A', false },
	{ 'S', false },
	{ 'D', false },
};

int CGame::m_moving_key_pressed_count = 0;

LRESULT CGame::WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch (msg)
	{
	case WM_KEYDOWN:
		if (m_key_pressed.find(wParam) != m_key_pressed.end() && !m_key_pressed[wParam])
		{
			m_key_pressed[wParam] = true;
			if (wParam == 'W' || wParam == 'A' || wParam == 'S' || wParam == 'D')
			{
				m_moving_key_pressed_count++;
			}
		}
		break;
	case WM_KEYUP:
		if (m_key_pressed.find(wParam) != m_key_pressed.end() && m_key_pressed[wParam])
		{
			m_key_pressed[wParam] = false;
			if (wParam == 'W' || wParam == 'A' || wParam == 'S' || wParam == 'D')
			{
				m_moving_key_pressed_count--;
			}
		}
		break;
	case WM_DESTROY:
		PostQuitMessage(0);
		break;
	}
	return DefWindowProc(hwnd, msg, wParam, lParam);
}

CGame::CGame()
{
	/* 读取游戏配置 */
	TiXmlDocument xml_doc;
	if (!xml_doc.LoadFile(GAME_INI_PATH))
	{
		cerr << "读取游戏配置文件失败：" << GAME_INI_PATH << endl;
		return;
	}

	TiXmlElement* xml_root = xml_doc.RootElement();
	xml_root->QueryUnsignedAttribute("graph_width", &GRAPH_WIDTH);
	xml_root->QueryUnsignedAttribute("graph_height", &GRAPH_HEIGHT);
	xml_root->QueryUnsignedAttribute("fps", &FPS);

	/* 初始化窗口 */
	auto hwnd = CGraphic::GetInstance()->InitWindow(&CGame::WndProc, GRAPH_WIDTH, GRAPH_HEIGHT);
	CGraphic::GetInstance()->InitDX(hwnd);

	/* 初始化关卡和角色 */
	m_is_game_quit = false;
	m_ship = CShipFC::GetInstance()->CreateShip(CVector3D(GRAPH_WIDTH / 2.0f, GRAPH_HEIGHT - 50.0f, 0.0f), CShip::EShipCamp::SC_PLAYER, CShip::EShipType::ST_BLUE_S);
	CGraphic::GetInstance()->LoadTex(L"assets/img/background.jpg", m_background);
}

CGame::~CGame()
{
	delete m_ship;
	DestroyInstance();
}

void CGame::CheckMessage()
{
	while (PeekMessage(&m_msg, nullptr, 0, 0, PM_REMOVE))
	{
		if (m_msg.message == WM_QUIT)
		{
			m_is_game_quit = true;
		}
		TranslateMessage(&m_msg);
		DispatchMessage(&m_msg);
	}
}

void CGame::Draw()
{
	CGraphic::GetInstance()->BeginDraw();
	m_ship->Draw();
	CGraphic::GetInstance()->DrawTex(m_background, CVector3D(0, 0, 0));
	CGraphic::GetInstance()->EndDraw();
}

int CGame::WinRun(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nShowCmd)
{
	static unsigned tick_ship_shoot = clock();
	static unsigned tick_bullet_move = clock();

	while (!m_is_game_quit)
	{
		CheckMessage();
		Draw();

		if (clock() - tick_ship_shoot > ONE_SEC / m_ship->GetFiringRate())
		{
			m_ship->Shoot();
			tick_ship_shoot = clock();
		}

		if (clock() - tick_bullet_move > ONE_SEC / CGame::FPS)
		{
			for (CNormalBullet* bullet : m_ship->GetNormalBullets())
			{
				bullet->Move(CVector3D(0, -bullet->GetVelocity(), 0));
			}
			tick_bullet_move = clock();
		}

		if (m_key_pressed['W'])
		{
			m_ship->Move(CVector3D(0, -m_ship->GetVelocity(), 0));
		}
		if (m_key_pressed['S'])
		{
			m_ship->Move(CVector3D(0, m_ship->GetVelocity(), 0));
		}
		if (m_key_pressed['A'])
		{
			m_ship->Move(CVector3D(-m_ship->GetVelocity(), 0, 0));
		}
		if (m_key_pressed['D'])
		{
			m_ship->Move(CVector3D(m_ship->GetVelocity(), 0, 0));
		}

		m_ship->CheckAndDestroyNormalBullets();
	}

	return 0;
}
