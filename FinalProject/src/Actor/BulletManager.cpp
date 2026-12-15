#include "BulletManager.h"

#include "Game.h"
#include "MapManager.h"
#include "SFXManager.h"
#include "VFXManager.h"

map<CBullet::EBulletType, unique_ptr<CBullet>> CBulletManager::m_bullet_map;

CBulletManager::CBulletManager()
{
	InitAssets();
	InitPool();
}

void CBulletManager::Expand(int new_pool_size, CBullet::EBulletType bullet_type)
{
	if (new_pool_size <= m_pool_sizes[static_cast<int>(bullet_type)])
	{
		return;
	}

	for (int i = m_pool_sizes[static_cast<int>(bullet_type)]; i < new_pool_size; i++)
	{
		int bullet_type_index = static_cast<int>(bullet_type);
		CBullet* bullet = m_bullet_map[bullet_type].get();
		map<int, unique_ptr<CSprite>> new_sprites;
		for (auto& pair : bullet->GetSprites())
		{
			new_sprites[pair.first] = make_unique<CSprite>(pair.second->GetImg(), pair.second->GetRowNum(), pair.second->GetColNum(), pair.second->GetCenter(), pair.second->GetPosition(), pair.second->GetRotation(), pair.second->GetScale(), pair.second->GetDirection(), pair.second->GetReadMode(), pair.second->GetPlayRow(), pair.second->GetPlayCol(), pair.second->GetFrameTerminal(), pair.second->GetCycleTerminal());
		}
		m_pools[bullet_type_index].push_back(make_unique<CBullet>(bullet->GetCenter(), bullet->GetPosition(), bullet->GetRotation(), bullet->GetScale(), bullet->GetWidth(), bullet->GetHeight(), bullet->GetVelocity(), bullet->GetHP(), bullet->GetMaxHP(), new_sprites, 0, CBullet::BF_PLAYER, bullet_type, bullet->GetAtk()));
		m_inactive[bullet_type_index].push_back(m_pools[bullet_type_index].back().get());
	}
	m_pool_sizes[static_cast<int>(bullet_type)] = new_pool_size;
}

void CBulletManager::ExpandAll(int new_pool_size)
{
	for (int i = 0; i < m_pool_sizes.size(); i++)
	{
		Expand(new_pool_size, static_cast<CBullet::EBulletType>(i));
	}
}

bool CBulletManager::CheckOutOfBoundary(CBullet* bullet)
{
	return bullet->GetPosition().x <= 0 || bullet->GetPosition().x >= CGame::GRAPH_WIDTH
		|| bullet->GetPosition().y <= 0 || bullet->GetPosition().y >= CGame::GRAPH_HEIGHT;
}

bool CBulletManager::DetectAndHandleCollision(CBullet* bullet, CActor* other)
{
	if (!bullet->DetectCollision(other))
	{
		return false;
	}
	if (dynamic_cast<CShip*>(other) && bullet->GetBulletFrom() == CBullet::BF_PLAYER)
	{
		CShip* ship = dynamic_cast<CShip*>(other);
		if (ship->GetShipCamp() == CShip::SC_ENEMY)
		{
			ship->TakeDamage(bullet->GetAtk());
			return true;
		}
	}
	if (dynamic_cast<CShip*>(other) && bullet->GetBulletFrom() == CBullet::BF_ENEMY)
	{
		CShip* ship = dynamic_cast<CShip*>(other);
		if (ship->GetShipCamp() == CShip::SC_PLAYER)
		{
			ship->TakeDamage(bullet->GetAtk());
			return true;
		}
	}
	return false;
}

void CBulletManager::InitAssets()
{
	TiXmlDocument xml_doc;
	if (!xml_doc.LoadFile(GAME_INI_PATH))
	{
		cerr << "读取游戏配置文件失败：" << GAME_INI_PATH << endl;
		return;
	}

	TiXmlElement* xml_root = xml_doc.RootElement();
	TiXmlElement* xml_bullets = xml_root->FirstChildElement("Bullets");

	for (TiXmlElement* xml_bullet = xml_bullets->FirstChildElement("Bullet"); xml_bullet; xml_bullet = xml_bullet->NextSiblingElement("Bullet"))
	{
		int width;
		int height;
		float scale;
		float velocity;
		CBullet::EBulletType type;

		xml_bullet->QueryIntAttribute("width", &width);
		xml_bullet->QueryIntAttribute("height", &height);
		xml_bullet->QueryFloatAttribute("scale", &scale);
		xml_bullet->QueryFloatAttribute("velocity", &velocity);
		xml_bullet->QueryIntAttribute("type", reinterpret_cast<int*>(&type));

		CVector3D center(width / 2.0f, height / 2.0f, 0);
		CVector3D position(0.0f, 0.0f, 0.0f);
		CVector3D rotation(0.0f, 0.0f, 0.0f);
		CVector3D scale_vec(scale, scale, 1.0f);

		map<int, unique_ptr<CSprite>> sprites_map;
		map<wstring, shared_ptr<Image>> img_map;

		for (TiXmlElement* xml_sprite = xml_bullet->FirstChildElement("sprite"); xml_sprite; xml_sprite = xml_sprite->NextSiblingElement("sprite"))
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
		m_bullet_map[type] = make_unique<CBullet>(center, position, rotation, scale_vec, width, height, velocity, 1, 1, sprites_map, 0, CBullet::BF_PLAYER, type, 1);
	}
}

void CBulletManager::InitPool()
{
	TiXmlDocument xml_doc;
	if (!xml_doc.LoadFile(GAME_INI_PATH))
	{
		cerr << "读取游戏配置文件失败：" << GAME_INI_PATH << endl;
		return;
	}

	TiXmlElement* xml_root = xml_doc.RootElement();
	TiXmlElement* xml_bullets = xml_root->FirstChildElement("Bullets");

	int pool_size = 0;
	xml_bullets->QueryIntAttribute("pool_size", &pool_size);

	m_pool_sizes = vector<int>(CBullet::EBulletType::BT_COUNT, 0);
	m_pools = vector<vector<unique_ptr<CBullet>>>(CBullet::EBulletType::BT_COUNT);
	m_active = vector<list<CBullet*>>(CBullet::EBulletType::BT_COUNT);
	m_inactive = vector<list<CBullet*>>(CBullet::EBulletType::BT_COUNT);

	ExpandAll(pool_size);
}

void CBulletManager::Create(const CVector3D& position, CBullet::EBulletFrom bullet_from, CBullet::EBulletType bullet_type, int atk)
{
	if (position.x <= 0 || position.x >= CGame::GRAPH_WIDTH || position.y <= 0 || position.y >= CGame::GRAPH_HEIGHT)
	{
		return;
	}

	if (m_inactive[static_cast<int>(bullet_type)].empty())
	{
		Expand(m_pool_sizes[static_cast<int>(bullet_type)] * 2, bullet_type);
	}

	CBullet* bullet = m_inactive[static_cast<int>(bullet_type)].back();
	bullet->SetPosition(position);
	bullet->SetBulletFrom(bullet_from);
	bullet->SetBulletType(bullet_type);
	bullet->SetAtk(atk);

	m_active[static_cast<int>(bullet_type)].push_back(bullet);
	m_inactive[static_cast<int>(bullet_type)].pop_back();
}

void CBulletManager::Update()
{
	for (int i = 0; i < m_pool_sizes.size(); i++)
	{
		for (auto it = m_active[i].begin(); it != m_active[i].end(); )
		{
			if (CheckOutOfBoundary(*it))
			{
				m_inactive[static_cast<int>((*it)->GetBulletType())].push_back(*it);
				it = m_active[static_cast<int>((*it)->GetBulletType())].erase(it);
				continue;
			}

			bool collision_detected = false;
			vector<list<CActor*>> active_obstacles = CMapManager::GetInstance()->GetActiveObstacles();
			for (int j = 0; j < active_obstacles.size(); j++)
			{
				for (auto obstacle_it = active_obstacles[j].begin(); obstacle_it != active_obstacles[j].end(); obstacle_it++)
				{
					collision_detected = DetectAndHandleCollision(*it, *obstacle_it);
					if (collision_detected)
					{
						m_inactive[static_cast<int>((*it)->GetBulletType())].push_back(*it);

						CSFXManager::GetInstance()->Play(CSFXManager::SFXT_HIT, false);
						CVFXManager::GetInstance()->Create((*it)->GetPosition(), CVFX::VFXT_HIT, 0.0f);

						it = m_active[static_cast<int>((*it)->GetBulletType())].erase(it);
						break;
					}
				}
				if (collision_detected)
				{
					break;
				}
			}
			if (collision_detected)
			{
				continue;
			}

			(*it)->Move(CVector3D(0, -(*it)->GetVelocity(), 0));
			(*it)->Update();
			it++;
		}
	}
}

void CBulletManager::Draw()
{
	for (int i = 0; i < m_pool_sizes.size(); i++)
	{
		for (auto it = m_active[i].begin(); it != m_active[i].end(); it++)
		{
			(*it)->Draw();
		}
	}
}
