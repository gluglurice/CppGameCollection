#include "Game.h"

#include "UI.h"
#include "Map.h"
#include "MapManager.h"
#include "Ship.h"
#include "ShipManager.h"
#include "Bullet.h"
#include "BulletManager.h"
#include "Item.h"

unsigned CGame::GRAPH_WIDTH;
unsigned CGame::GRAPH_HEIGHT;
unsigned CGame::FPS;
float CGame::DELTA_TIME;
float CGame::SCALE;

map<WPARAM, bool> CGame::m_key_pressed = {
	{ 'W', false },
	{ 'A', false },
	{ 'S', false },
	{ 'D', false },
};

unsigned CGame::m_tick_ship_shoot = clock();
unsigned CGame::m_tick_bullet_move = clock();

LRESULT CGame::WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch (msg)
	{
	case WM_KEYDOWN:
		if (m_key_pressed.find(wParam) != m_key_pressed.end() && !m_key_pressed[wParam])
		{
			m_key_pressed[wParam] = true;
		}
		break;
	case WM_KEYUP:
		if (m_key_pressed.find(wParam) != m_key_pressed.end() && m_key_pressed[wParam])
		{
			m_key_pressed[wParam] = false;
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
	xml_root->QueryFloatAttribute("delta_time", &DELTA_TIME);
	xml_root->QueryFloatAttribute("scale", &SCALE);

	/* 初始化窗口 */
	auto hwnd = CGraphic::GetInstance()->InitWindow(&CGame::WndProc, GRAPH_WIDTH, GRAPH_HEIGHT);
	CGraphic::GetInstance()->InitDX(hwnd);
	CGraphic::GetInstance()->m_pDevice->SetRenderState(D3DRS_ZENABLE, false);

	/* 初始化关卡和角色 */
	m_is_game_quit = false;
	level = 0;
	m_ship = CShipManager::GetInstance()->Create(CVector3D(GRAPH_WIDTH / 2.0f, GRAPH_HEIGHT - 50.0f, 0.0f), CShip::EShipCamp::SC_PLAYER, CShip::EShipType::ST_BLUE_S);
	m_map.push_back(CMapManager::GetInstance()->GetMap(level));
	int map_cycle_count = 1 + (GRAPH_HEIGHT / m_map[0]->GetHeight() ? GRAPH_HEIGHT > m_map[0]->GetHeight() : 1);
	for (int i = 1; i < map_cycle_count; ++i)
	{
		m_map.push_back(CMapManager::GetInstance()->GetMap(level));
		m_map[i]->SetPosition(CVector3D(0, -i * m_map[0]->GetHeight(), 0));
	}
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

void CGame::ListenShipMoveEvent()
{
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
}

void CGame::Update()
{
	if (clock() - m_tick_ship_shoot > ONE_SEC / m_ship->GetFiringRate())
	{
		m_ship->Shoot();
		m_tick_ship_shoot = clock();
	}

	if (clock() - m_tick_bullet_move > ONE_SEC / CGame::FPS)
	{
		m_ship->Update();
		CBulletManager::GetInstance()->Update();
		for (auto& map : m_map)
		{
			map->Move(CVector3D(0, m_map[0]->GetVelocity(), 0));
			map->Update();
		}
		m_tick_bullet_move = clock();
	}
}

void CGame::Draw()
{
	CGraphic::GetInstance()->BeginDraw();
	for (auto& map : m_map)
	{
		map->Draw();
	}
	m_ship->Draw();
	CBulletManager::GetInstance()->Draw();
	CGraphic::GetInstance()->EndDraw();
}

int CGame::WinRun(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nShowCmd)
{
	while (!m_is_game_quit)
	{
		CheckMessage();
		Draw();
		Update();
		ListenShipMoveEvent();
	}
	return 0;
}
