#include "Game.h"

#include "UIManager.h"
#include "SFXManager.h"
#include "VFXManager.h"
#include "MapManager.h"
#include "ShipManager.h"
#include "BulletManager.h"
#include "ItemManager.h"

int CGame::GRAPH_WIDTH;
int CGame::GRAPH_HEIGHT;
int CGame::FPS;
float CGame::SCALE;

map<WPARAM, vector<bool>> CGame::m_key_pressed = {
	{ 'A', { false, false } },
	{ 'D', { false, false } },
	{ 'R', { false, false } },
	{ ' ', { false, false } },
};

unsigned CGame::m_tick_update = clock();
unsigned CGame::m_tick_ship_shoot = clock();
unsigned CGame::m_tick_fever = clock();
float CGame::m_fever_time;
float CGame::m_fever_velocity_times;
int CGame::m_ship_index = 0;

LRESULT CGame::WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch (msg)
	{
	case WM_KEYDOWN:
		if (m_key_pressed.find(wParam) != m_key_pressed.end() && !m_key_pressed[wParam][0])
		{
			m_key_pressed[wParam][0] = true;
		}
		break;
	case WM_KEYUP:
		if (m_key_pressed.find(wParam) != m_key_pressed.end() && m_key_pressed[wParam][0])
		{
			m_key_pressed[wParam][0] = false;
			m_key_pressed[wParam][1] = false;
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

	string game_name = xml_root->Attribute("name");
	wstring game_name_w(game_name.begin(), game_name.end());
	xml_root->QueryIntAttribute("graph_width", &GRAPH_WIDTH);
	xml_root->QueryIntAttribute("graph_height", &GRAPH_HEIGHT);
	xml_root->QueryIntAttribute("fps", &FPS);
	xml_root->QueryFloatAttribute("scale", &SCALE);
	xml_root->QueryFloatAttribute("fever_time", &m_fever_time);
	xml_root->QueryFloatAttribute("fever_velocity_times", &m_fever_velocity_times);

	/* 初始化窗口 */
	auto hwnd = CGraphic::GetInstance()->InitWindow(&CGame::WndProc, GRAPH_WIDTH, GRAPH_HEIGHT, game_name_w);
	CGraphic::GetInstance()->InitDX(hwnd);
	CGraphic::GetInstance()->m_pDevice->SetRenderState(D3DRS_ZENABLE, false);

	/* 开始菜单 */
	Menu();
}

void CGame::CheckMessage()
{
	while (PeekMessage(&m_msg, nullptr, 0, 0, PM_REMOVE))
	{
		if (m_msg.message == WM_QUIT)
		{
			m_game_state = GS_QUIT;
		}
		TranslateMessage(&m_msg);
		DispatchMessage(&m_msg);
	}
}

void CGame::ListenMenuEvent()
{
	if (m_key_pressed[' '][0] && !m_key_pressed[' '][1])
	{
		m_game_state = GS_PLAYING;
		CSFXManager::GetInstance()->StopAll();
		Start();
	}
	if (m_key_pressed['A'][0] && !m_key_pressed['A'][1])
	{
		m_key_pressed['A'][1] = true;
		m_ship_index = (m_ship_index - 1 + CShipManager::GetInstance()->GetOperableShipCount()) % CShipManager::GetInstance()->GetOperableShipCount();
		m_ship = CShipManager::GetInstance()->CreateOperableShip(CVector3D(GRAPH_WIDTH / 2.0f, GRAPH_HEIGHT * 0.8f, 0.0f), m_ship_index);
	}
	if (m_key_pressed['D'][0] && !m_key_pressed['D'][1])
	{
		m_key_pressed['D'][1] = true;
		m_ship_index = (m_ship_index + 1) % CShipManager::GetInstance()->GetOperableShipCount();
		m_ship = CShipManager::GetInstance()->CreateOperableShip(CVector3D(GRAPH_WIDTH / 2.0f, GRAPH_HEIGHT * 0.8f, 0.0f), m_ship_index);
	}
}

void CGame::ListenShipMoveEvent()
{
	if (m_key_pressed['A'][0])
	{
		m_ship->Move(CVector3D(-m_ship->GetVelocity(), 0, 0));
	}
	if (m_key_pressed['D'][0])
	{
		m_ship->Move(CVector3D(m_ship->GetVelocity(), 0, 0));
	}
}

void CGame::ListenRestartEvent()
{
	if (m_key_pressed['R'][0])
	{
		m_key_pressed['R'][1] = true;
		Start();
		CBulletManager::GetInstance()->ClearActive();
		CMapManager::GetInstance()->ClearActive();
	}
	if (m_key_pressed[' '][0])
	{
		m_key_pressed[' '][1] = true;
		CSFXManager::GetInstance()->StopAll();
		Menu();
		CBulletManager::GetInstance()->ClearActive();
		CMapManager::GetInstance()->ClearActive();
	}
}

void CGame::Menu()
{
	m_game_state = GS_MENU;
	m_level = 0;
	if (m_concat_map.size() == 0)
	{
		m_concat_map = CMapManager::GetInstance()->GetConcatMap(m_level);
	}
	m_ship = CShipManager::GetInstance()->CreateOperableShip(CVector3D(GRAPH_WIDTH / 2.0f, GRAPH_HEIGHT * 0.8f, 0.0f), m_ship_index);
	CSFXManager::GetInstance()->Play(CSFXManager::SFXT_BGM_MENU, true, -1.0f, true);
}

void CGame::Start()
{
	m_game_state = GS_PLAYING;
	m_level = 0;
	m_score = 0;
	if (m_concat_map.size() == 0)
	{
		m_concat_map = CMapManager::GetInstance()->GetConcatMap(m_level);
	}
	m_ship = CShipManager::GetInstance()->CreateOperableShip(CVector3D(GRAPH_WIDTH / 2.0f, GRAPH_HEIGHT * 0.8f, 0.0f), m_ship_index);
	CSFXManager::GetInstance()->Play(CSFXManager::SFXT_BGM_GAME, true, -1.0f, true);
}

void CGame::SaveBestScore()
{
	TiXmlDocument xml_doc;
	if (!xml_doc.LoadFile(GAME_INI_PATH))
	{
		cerr << "读取游戏配置文件失败：" << GAME_INI_PATH << endl;
		return;
	}

	TiXmlElement* xml_root = xml_doc.RootElement();
	TiXmlElement* xml_ui = xml_root->FirstChildElement("UI");
	if (m_score > CUIManager::GetInstance()->GetBestScore())
	{
		CUIManager::GetInstance()->SetBestScore(m_score);
		xml_ui->SetAttribute("best_score", m_score);
		xml_doc.SaveFile(GAME_INI_PATH);
	}
}

void CGame::Update()
{
	switch (m_game_state)
	{
	case GS_MENU:
	{
		if (clock() - m_tick_update > ONE_SEC / CGame::FPS)
		{
			if (clock() - m_tick_ship_shoot > ONE_SEC / m_ship->GetFiringRate())
			{
				m_ship->Shoot();
				m_tick_ship_shoot = clock();
			}

			for (auto& map : m_concat_map)
			{
				map->Move(CVector3D(0, m_concat_map[0]->GetVelocity(), 0));
				map->Update();
			}
			CBulletManager::GetInstance()->Update();
			m_ship->Update();
			CVFXManager::GetInstance()->Update();
			m_tick_update = clock();
		}
	}
	break;
	case GS_PLAYING:
	{
		if (clock() - m_tick_ship_shoot > ONE_SEC / m_ship->GetFiringRate())
		{
			m_ship->Shoot();
			m_tick_ship_shoot = clock();
		}

		if (clock() - m_tick_update > ONE_SEC / CGame::FPS)
		{
			if (m_ship->GetMP() >= m_ship->GetMaxMP())
			{
				m_game_state = GS_FEVER;
				CMapManager::GetInstance()->StartFever();
				CSFXManager::GetInstance()->StopAll();
				CSFXManager::GetInstance()->Play(CSFXManager::SFXT_BGM_FEVER, true, -1.0f, true);
				CVFXManager::GetInstance()->Create(CVector3D(GRAPH_WIDTH / 2.0f, GRAPH_HEIGHT / 2.0f, 0.0f), CVFX::VFXT_FEVER, -1.0f, CSprite::PS_CYCLE);
				m_tick_fever = clock();
				break;
			}
			if (m_ship->GetHP() <= 0)
			{
				m_ship->Destroy();
				m_ship->SetPosition(CVector3D(static_cast<float>(GRAPH_WIDTH + 100), 0.0f, 0.0f));
				m_game_state = GS_GAME_OVER;
				SaveBestScore();
				CSFXManager::GetInstance()->Play(CSFXManager::SFXT_BGM_GAME, true, 0.3f, true);
				break;
			}
			for (auto& map : m_concat_map)
			{
				map->Move(CVector3D(0, m_concat_map[0]->GetVelocity(), 0));
				map->Update();
			}
			if (CMapManager::GetInstance()->GetShouldGenerateObstacles())
			{
				CMapManager::GetInstance()->CreateObstacles();
			}
			CMapManager::GetInstance()->Update();
			CBulletManager::GetInstance()->Update();
			m_ship->Update();
			CVFXManager::GetInstance()->Update();
			m_score += static_cast<int>(m_ship->GetVelocity());
			m_tick_update = clock();
		}
	}
	break;
	case GS_FEVER:
	{
		if (clock() - m_tick_ship_shoot > ONE_SEC / m_ship->GetFiringRate())
		{
			m_ship->Shoot();
			m_tick_ship_shoot = clock();
		}
		if (clock() - m_tick_fever > ONE_SEC * m_fever_time)
		{
			m_ship->SetMP(0);
			m_ship->SetShield(0);
			m_game_state = GS_PLAYING;
			CMapManager::GetInstance()->EndFever();
			CSFXManager::GetInstance()->StopAll();
			CSFXManager::GetInstance()->Play(CSFXManager::SFXT_BGM_GAME, true, -1.0f, true);
			CVFXManager::GetInstance()->Destroy(CVFX::VFXT_FEVER);
			m_tick_fever = clock();
		}

		if (clock() - m_tick_update > ONE_SEC / CGame::FPS)
		{
			if (m_ship->GetHP() <= 0)
			{
				m_ship->Destroy();
				m_ship->SetPosition(CVector3D(static_cast<float>(GRAPH_WIDTH + 100), 0.0f, 0.0f));
				m_game_state = GS_GAME_OVER;
				SaveBestScore();
				CSFXManager::GetInstance()->Play(CSFXManager::SFXT_BGM_FEVER, true, 0.3f, true);
				break;
			}
			for (auto& map : m_concat_map)
			{
				map->Move(CVector3D(0, m_concat_map[0]->GetVelocity() * m_fever_velocity_times, 0));
				map->Update();
			}
			if (CMapManager::GetInstance()->GetShouldGenerateObstacles())
			{
				CMapManager::GetInstance()->CreateObstacles();
			}
			CMapManager::GetInstance()->Update();
			CBulletManager::GetInstance()->Update();
			m_ship->Update();
			CVFXManager::GetInstance()->Update();
			m_score += static_cast<int>(m_ship->GetVelocity() * m_fever_velocity_times);
			m_tick_update = clock();
		}
	}
	break;
	case GS_GAME_OVER:
	{
		if (m_ship->GetMP() >= m_ship->GetMaxMP())
		{
			m_ship->SetMP(0);
			CMapManager::GetInstance()->EndFever();
			m_tick_fever = clock();
		}

		if (clock() - m_tick_update > ONE_SEC / CGame::FPS)
		{
			for (auto& map : m_concat_map)
			{
				map->Move(CVector3D(0, m_concat_map[0]->GetVelocity(), 0));
				map->Update();
			}
			if (CMapManager::GetInstance()->GetShouldGenerateObstacles())
			{
				CMapManager::GetInstance()->CreateObstacles();
			}
			CMapManager::GetInstance()->Update();
			CBulletManager::GetInstance()->Update();
			m_ship->Update();
			CVFXManager::GetInstance()->Update();
			m_tick_update = clock();
		}
	}
	break;
	default:
		break;
	}
}

void CGame::Draw()
{
	CGraphic::GetInstance()->BeginDraw();

	/* 地图 */
	for (auto& map : m_concat_map)
	{
		map->Draw();
	}
	CMapManager::GetInstance()->DrawObstacles();

	/* 子弹 */
	CBulletManager::GetInstance()->Draw();

	/* 飞机 */
	if (m_ship->GetHP() > 0)
	{
		m_ship->Draw();
	}

	/* 特效 */
	CVFXManager::GetInstance()->Draw();

	/* UI */
	switch (m_game_state)
	{
	case GS_MENU:
		CUIManager::GetInstance()->DrawMenu();
		break;
	case GS_GAME_OVER:
		CUIManager::GetInstance()->DrawGameOver();
		CUIManager::GetInstance()->DrawScore(m_score);
		break;
	case GS_PLAYING:
	case GS_FEVER:
		CUIManager::GetInstance()->DrawScore(m_score);
		CUIManager::GetInstance()->DrawPower(m_ship->GetMP() / (m_ship->GetMaxMP() / 3));
		break;
	}

	CGraphic::GetInstance()->EndDraw();
}

void CGame::Destroy()
{
	CSFXManager::GetInstance()->Destroy();
}

float CGame::GetFeverVelocityTimes()
{
	return m_fever_velocity_times;
}

CShip* CGame::GetShip()
{
	return m_ship.get();
}

int CGame::WinRun(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nShowCmd)
{
	while (m_game_state != GS_QUIT)
	{
		while (m_game_state == GS_MENU)
		{
			CheckMessage();
			Draw();
			Update();
			ListenMenuEvent();
		}
		while (m_game_state == GS_PLAYING || m_game_state == GS_FEVER)
		{
			CheckMessage();
			Draw();
			Update();
			ListenShipMoveEvent();
		}
		while (m_game_state == GS_GAME_OVER)
		{
			CheckMessage();
			Draw();
			Update();
			ListenRestartEvent();
		}
	}
	Destroy();
	return 0;
}
