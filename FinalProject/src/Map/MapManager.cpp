#include "MapManager.h"

#include <random>
#include <fstream>
#include <sstream>

#include "Game.h"
#include "ShipManager.h"
#include "ItemManager.h"
#include "SFXManager.h"
#include "VFXManager.h"

vector<unique_ptr<CMap>> CMapManager::m_maps;
vector<vector<vector<int>>> CMapManager::m_obstacles;

CMapManager::CMapManager()
{
	InitAssets();
	InitPool();
}

void CMapManager::Expand(int new_pool_size, int type_index)
{
	if (new_pool_size <= m_pool_sizes[type_index])
	{
		return;
	}

	for (int i = m_pool_sizes[type_index]; i < new_pool_size; i++)
	{
		unique_ptr<CActor> actor;
		if (type_index < CShip::ST_COUNT)
		{
			actor = CShipManager::GetInstance()->Create(CVector3D(0, 0, 0), CShip::SC_ENEMY, static_cast<CShip::EShipType>(type_index));
		}
		else
		{
			actor = CItemManager::GetInstance()->Create(CVector3D(0, 0, 0), static_cast<CItem::EItemType>(type_index - CShip::ST_COUNT));
		}
		m_pools[type_index].push_back(move(actor));
		m_inactive[type_index].push_back(m_pools[type_index].back().get());
	}
	m_pool_sizes[type_index] = new_pool_size;
}

void CMapManager::ExpandAll(int new_pool_size)
{
	for (int i = 0; i < m_pool_sizes.size(); i++)
	{
		Expand(new_pool_size, i);
	}
}

bool CMapManager::CheckOutOfBoundary(CActor* actor)
{
	if (actor->GetPosition().y >= CGame::GRAPH_HEIGHT)
	{
		return true;
	}
	return false;
}

void CMapManager::DetectAndHandleCollision(CActor* actor, CActor* other)
{
	if (!actor->DetectCollision(other))
	{
		return;
	}
	if (dynamic_cast<CShip*>(other))
	{
		CShip* ship = dynamic_cast<CShip*>(other);
		if (dynamic_cast<CItem*>(actor))
		{
			CItem* item = dynamic_cast<CItem*>(actor);
			if (ship->GetShipCamp() == CShip::SC_PLAYER)
			{
				ship->TakeItem(item);
				item->SetHP(0);
			}
		}
		if (dynamic_cast<CShip*>(actor))
		{
			CShip* obstacle = dynamic_cast<CShip*>(actor);
			if (ship->GetShipCamp() == CShip::SC_PLAYER)
			{
				ship->TakeDamage(ship->GetMaxHP());
				obstacle->SetHP(0);
			}
		}
	}
}

void CMapManager::InitAssets()
{
	TiXmlDocument xml_doc;
	if (!xml_doc.LoadFile(GAME_INI_PATH))
	{
		cerr << "读取XML文件失败：" << GAME_INI_PATH << endl;
		return;
	}

	TiXmlElement* xml_root = xml_doc.RootElement();
	TiXmlElement* xml_maps = xml_root->FirstChildElement("Maps");
	for (TiXmlElement* xml_map = xml_maps->FirstChildElement("Map"); xml_map; xml_map = xml_map->NextSiblingElement("Map"))
	{
		int level = 0;

		int width;
		int height;
		float scale;
		float velocity;

		xml_map->QueryIntAttribute("width", &width);
		xml_map->QueryIntAttribute("height", &height);
		xml_map->QueryFloatAttribute("scale", &scale);
		xml_map->QueryFloatAttribute("velocity", &velocity);

		CVector3D center(0.0f, (height - CGame::GRAPH_HEIGHT) * scale, 0.0f);
		CVector3D position(0.0f, 0.0f, 0.0f);
		CVector3D rotation(0.0f, 0.0f, 0.0f);
		CVector3D scale_vec(scale, scale, 1.0f);

		map<int, unique_ptr<CSprite>> sprites_map;
		map<wstring, shared_ptr<Image>> img_map;

		for (TiXmlElement* xml_sprite = xml_map->FirstChildElement("sprite"); xml_sprite; xml_sprite = xml_sprite->NextSiblingElement("sprite"))
		{
			int sprite_state;
			int row_num;
			int col_num;
			CSprite::Direction direction;
			CSprite::ReadMode read_mode;
			int play_row;
			int play_col;
			float frame_terminal;
			float cycle_terminal;

			shared_ptr<Image> img;

			xml_sprite->QueryIntAttribute("state", reinterpret_cast<int*>(&sprite_state));
			xml_sprite->QueryIntAttribute("row_num", &row_num);
			xml_sprite->QueryIntAttribute("col_num", &col_num);
			xml_sprite->QueryIntAttribute("direction", reinterpret_cast<int*>(&direction));
			xml_sprite->QueryIntAttribute("read_mode", reinterpret_cast<int*>(&read_mode));
			xml_sprite->QueryIntAttribute("play_row", &play_row);
			xml_sprite->QueryIntAttribute("play_col", &play_col);
			xml_sprite->QueryFloatAttribute("frame_terminal", &frame_terminal);
			xml_sprite->QueryFloatAttribute("cycle_terminal", &cycle_terminal);
			string img_path = xml_sprite->Attribute("img_path");
			wstring img_path_w(img_path.begin(), img_path.end());

			if (img_map.find(img_path_w) != img_map.end())
			{
				img = img_map[img_path_w];
			}
			else
			{
				img = make_shared<Image>();
				CGraphic::GetInstance()->LoadTex(img_path_w.c_str(), *img);
				img_map[img_path_w] = img;
			}
			int sprite_index = sprite_state;
			sprites_map[sprite_index] = make_unique<CSprite>(img, row_num, col_num, center, position, rotation, scale_vec, direction, read_mode, play_row, play_col, frame_terminal, cycle_terminal);
		}
		m_maps.push_back(make_unique<CMap>(center, position, rotation, scale_vec, width, height, velocity, 1, 1, sprites_map, 0));
		level++;
	}
}

void CMapManager::InitPool()
{
	TiXmlDocument xml_doc;
	if (!xml_doc.LoadFile(GAME_INI_PATH))
	{
		cerr << "读取游戏配置文件失败：" << GAME_INI_PATH << endl;
		return;
	}

	TiXmlElement* xml_root = xml_doc.RootElement();
	TiXmlElement* xml_maps = xml_root->FirstChildElement("Maps");
	TiXmlElement* xml_obstacles = xml_maps->FirstChildElement("Obstacles");

	int pool_size = 0;

	xml_obstacles->QueryIntAttribute("width", &m_obstacle_width);
	xml_obstacles->QueryIntAttribute("height", &m_obstacle_height);
	xml_obstacles->QueryIntAttribute("pool_size", &pool_size);
	string obstacles_path = xml_obstacles->Attribute("src_path");

	ifstream infile(obstacles_path, ios::in);
	if (!infile)
	{
		cerr << "无法打开障碍物配置文件：" << obstacles_path << endl;
		return;
	}
	int type_index = 0;
	while (!infile.eof())
	{
		string line;
		getline(infile, line);
		if (line.empty())
		{
			type_index++;
			continue;
		}
		if (m_obstacles.size() <= type_index)
		{
			m_obstacles.push_back(vector<vector<int>>());
		}
		istringstream iss(line);
		m_obstacles[type_index].push_back(vector<int>());
		int type;
		while (iss >> type)
		{
			m_obstacles[type_index].back().push_back(type);
		}
	}

	int obstacle_type_count = CShip::ST_COUNT + CItem::IT_COUNT;
	m_pool_sizes = vector<int>(obstacle_type_count, 0);
	m_pools = vector<vector<unique_ptr<CActor>>>(obstacle_type_count);
	m_active = vector<list<CActor*>>(obstacle_type_count);
	m_inactive = vector<list<CActor*>>(obstacle_type_count);

	ExpandAll(pool_size);
}

void CMapManager::ClearActive()
{
	for (int i = 0; i < m_pool_sizes.size(); i++)
	{
		for (auto it = m_active[i].begin(); it != m_active[i].end(); )
		{
			m_inactive[i].push_back(*it);
			it = m_active[i].erase(it);
		}
	}
}

bool CMapManager::GetShouldGenerateObstacles()
{
	return m_should_generate_obstacles;
}

vector<list<CActor*>> CMapManager::GetActiveObstacles()
{
	return m_active;
}

vector<unique_ptr<CMap>> CMapManager::GetConcatMap(int level)
{
	vector<unique_ptr<CMap>> concat_map;
	if (level < 0 || level >= static_cast<int>(m_maps.size()))
	{
		return concat_map;
	}

	CMap* map = m_maps[level].get();

	CActor::SpritesMap new_sprites;
	for (auto& pair : map->GetSprites())
	{
		new_sprites[pair.first] = make_unique<CSprite>(pair.second->GetImg(), pair.second->GetRowNum(), pair.second->GetColNum(), pair.second->GetCenter(), pair.second->GetPosition(), pair.second->GetRotation(), pair.second->GetScale(), pair.second->GetDirection(), pair.second->GetReadMode(), pair.second->GetPlayRow(), pair.second->GetPlayCol(), pair.second->GetFrameTerminal(), pair.second->GetCycleTerminal());
	}

	int cycle_count = 1 + (CGame::GRAPH_HEIGHT > map->GetHeight() ? CGame::GRAPH_HEIGHT / map->GetHeight() : 1);
	for (int i = 0; i < cycle_count; ++i)
	{
		concat_map.push_back(make_unique<CMap>(map->GetCenter(), map->GetPosition(), map->GetRotation(), map->GetScale(), map->GetWidth(), map->GetHeight(), map->GetVelocity(), map->GetHP(), map->GetMaxHP(), new_sprites, map->GetCurSprite()));
		concat_map[i]->SetPosition(CVector3D(0.0f, static_cast<float>(-i * map->GetHeight()), 0.0f));
	}

	return concat_map;
}

void CMapManager::CreateObstacles(float velocity)
{
	int obstacles_type_index = rand() % m_obstacles.size();

	int row = static_cast<int>(m_obstacles[obstacles_type_index].size());
	int col = static_cast<int>(m_obstacles[obstacles_type_index][0].size());
	for (int i = 0; i < row; ++i)
	{
		for (int j = 0; j < col; ++j)
		{
			int obstacle_type = m_obstacles[obstacles_type_index][i][j] - 1;
			if (obstacle_type < 0 || obstacle_type >= CShip::ST_COUNT + CItem::IT_COUNT)
			{
				continue;
			}
			if (m_inactive[obstacle_type].empty())
			{
				Expand(m_pool_sizes[obstacle_type] * 2, obstacle_type);
			}
			CActor* actor = m_inactive[obstacle_type].back();
			actor->SetPosition(CVector3D(static_cast<float>((j + 0.5f) * m_obstacle_width), static_cast<float>((i - row + 0.5f) * m_obstacle_height), 0.0f));
			actor->SetHP(actor->GetMaxHP());
			if (velocity >= 0.0f)
			{
				actor->SetVelocity(velocity);
			}
			actor->UpdateState(0);
			m_active[obstacle_type].push_back(actor);
			m_inactive[obstacle_type].pop_back();
		}
	}
}

void CMapManager::StartFever()
{
	for (int i = 0; i < m_pool_sizes.size(); i++)
	{
		for (auto it = m_pools[i].begin(); it != m_pools[i].end(); it++)
		{
			if ((*it)->GetVelocity() == (*it)->GetOriginalVelocity())
			{
				(*it)->SetVelocity((*it)->GetVelocity() * CGame::GetInstance()->GetFeverVelocityTimes());
			}
		}
	}
}

void CMapManager::EndFever()
{
	for (int i = 0; i < m_pool_sizes.size(); i++)
	{
		for (auto it = m_pools[i].begin(); it != m_pools[i].end(); it++)
		{
			if ((*it)->GetVelocity() != (*it)->GetOriginalVelocity())
			{
				(*it)->SetVelocity((*it)->GetOriginalVelocity());
			}
		}
	}
}

void CMapManager::Update()
{
	bool should_generate_obstacles = true;
	for (int i = 0; i < m_pool_sizes.size(); i++)
	{
		for (auto it = m_active[i].begin(); it != m_active[i].end(); )
		{
			if (CheckOutOfBoundary(*it))
			{
				m_inactive[i].push_back(*it);
				it = m_active[i].erase(it);
				continue;
			}

			if ((*it)->GetHP() <= 0)
			{
				m_inactive[i].push_back(*it);
				(*it)->Destroy();
				it = m_active[i].erase(it);
				continue;
			}

			CActor* ship = CGame::GetInstance()->GetShip();
			DetectAndHandleCollision(*it, ship);

			(*it)->Move(CVector3D(0, (*it)->GetVelocity(), 0));
			(*it)->Update();

			if (should_generate_obstacles && (*it)->GetPosition().y - (*it)->GetCenter().y <= 0)
			{
				should_generate_obstacles = false;
			}

			it++;
		}
	}
	m_should_generate_obstacles = should_generate_obstacles;
}

void CMapManager::DrawObstacles()
{
	for (int i = 0; i < m_pool_sizes.size(); i++)
	{
		for (auto it = m_active[i].begin(); it != m_active[i].end(); it++)
		{
			(*it)->Draw();
		}
	}
}
