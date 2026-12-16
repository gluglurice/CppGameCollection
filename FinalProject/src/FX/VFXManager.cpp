#include "VFXManager.h"

#include "Game.h"

map<CVFX::EVFXType, unique_ptr<CVFX>> CVFXManager::m_vfx_map;

void CVFXManager::Expand(int new_pool_size, CVFX::EVFXType vfx_type)
{
	if (new_pool_size <= m_pool_sizes[static_cast<int>(vfx_type)])
	{
		return;
	}

	for (int i = m_pool_sizes[static_cast<int>(vfx_type)]; i < new_pool_size; i++)
	{
		int vfx_type_index = static_cast<int>(vfx_type);
		CVFX* vfx = m_vfx_map[vfx_type].get();
		map<int, unique_ptr<CSprite>> new_sprites;
		for (auto& pair : vfx->GetSprites())
		{
			new_sprites[pair.first] = make_unique<CSprite>(pair.second->GetImg(), pair.second->GetRowNum(), pair.second->GetColNum(), pair.second->GetCenter(), pair.second->GetPosition(), pair.second->GetRotation(), pair.second->GetScale(), pair.second->GetDirection(), pair.second->GetReadMode(), pair.second->GetPlayRow(), pair.second->GetPlayCol(), pair.second->GetFrameTerminal(), pair.second->GetCycleTerminal());
		}
		m_pools[vfx_type_index].push_back(make_unique<CVFX>(vfx->GetCenter(), vfx->GetPosition(), vfx->GetRotation(), vfx->GetScale(), vfx->GetWidth(), vfx->GetHeight(), vfx->GetVelocity(), vfx->GetHP(), vfx->GetMaxHP(), new_sprites, 0, vfx_type));
		m_inactive[vfx_type_index].push_back(m_pools[vfx_type_index].back().get());
	}
	m_pool_sizes[static_cast<int>(vfx_type)] = new_pool_size;
}

void CVFXManager::ExpandAll(int new_pool_size)
{
	for (int i = 0; i < m_pool_sizes.size(); i++)
	{
		Expand(new_pool_size, static_cast<CVFX::EVFXType>(i));
	}
}

CVFXManager::CVFXManager()
{
	InitAssets();
	InitPool();
}

void CVFXManager::InitAssets()
{
	TiXmlDocument xml_doc;
	if (!xml_doc.LoadFile(GAME_INI_PATH))
	{
		cerr << "读取游戏配置文件失败：" << GAME_INI_PATH << endl;
		return;
	}

	TiXmlElement* xml_root = xml_doc.RootElement();
	TiXmlElement* xml_fx = xml_root->FirstChildElement("FX");

	for (TiXmlElement* xml_vfx = xml_fx->FirstChildElement("VFX"); xml_vfx; xml_vfx = xml_vfx->NextSiblingElement("VFX"))
	{
		int width;
		int height;
		float scale;
		float velocity;
		CVFX::EVFXType type;

		xml_vfx->QueryIntAttribute("width", &width);
		xml_vfx->QueryIntAttribute("height", &height);
		xml_vfx->QueryFloatAttribute("scale", &scale);
		xml_vfx->QueryFloatAttribute("velocity", &velocity);
		xml_vfx->QueryIntAttribute("type", reinterpret_cast<int*>(&type));

		CVector3D center(width / 2.0f, height / 2.0f, 0);
		CVector3D position(0.0f, 0.0f, 0.0f);
		CVector3D rotation(0.0f, 0.0f, 0.0f);
		CVector3D scale_vec(scale, scale, 1.0f);

		map<int, unique_ptr<CSprite>> sprites_map;
		map<wstring, shared_ptr<Image>> img_map;

		for (TiXmlElement* xml_sprite = xml_vfx->FirstChildElement("sprite"); xml_sprite; xml_sprite = xml_sprite->NextSiblingElement("sprite"))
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
		m_vfx_map[type] = make_unique<CVFX>(center, position, rotation, scale_vec, width, height, velocity, 1, 1, sprites_map, 0, type);
	}
}

void CVFXManager::InitPool()
{
	TiXmlDocument xml_doc;
	if (!xml_doc.LoadFile(GAME_INI_PATH))
	{
		cerr << "读取游戏配置文件失败：" << GAME_INI_PATH << endl;
		return;
	}

	TiXmlElement* xml_root = xml_doc.RootElement();
	TiXmlElement* xml_fx = xml_root->FirstChildElement("FX");

	int pool_size = 0;
	xml_fx->QueryIntAttribute("pool_size", &pool_size);

	m_pool_sizes = vector<int>(CVFX::EVFXType::VFXT_COUNT, 0);
	m_pools = vector<vector<unique_ptr<CVFX>>>(CVFX::EVFXType::VFXT_COUNT);
	m_active = vector<list<CVFX*>>(CVFX::EVFXType::VFXT_COUNT);
	m_inactive = vector<list<CVFX*>>(CVFX::EVFXType::VFXT_COUNT);

	ExpandAll(pool_size);
}

void CVFXManager::Create(const CVector3D& position, CVFX::EVFXType vfx_type, float velocity, CSprite::PlayState play_state)
{
	if (position.x < 0 || position.x >= CGame::GRAPH_WIDTH || position.y < 0 || position.y >= CGame::GRAPH_HEIGHT)
	{
		return;
	}

	if (m_inactive[static_cast<int>(vfx_type)].empty())
	{
		Expand(m_pool_sizes[static_cast<int>(vfx_type)] * 2, vfx_type);
	}

	CVFX* vfx = m_inactive[static_cast<int>(vfx_type)].back();
	vfx->SetPosition(position);
	vfx->SetVFXType(vfx_type);
	if (velocity < 0.0f)
	{
		velocity = m_vfx_map[vfx_type]->GetVelocity();
	}
	vfx->SetVelocity(velocity);
	vfx->UpdateState(0, play_state);

	m_active[static_cast<int>(vfx_type)].push_back(vfx);
	m_inactive[static_cast<int>(vfx_type)].pop_back();
}

void CVFXManager::Destroy(CVFX::EVFXType vfx_type)
{
	for (auto it = m_active[static_cast<int>(vfx_type)].begin(); it != m_active[static_cast<int>(vfx_type)].end(); )
	{
		m_inactive[static_cast<int>(vfx_type)].push_back(*it);
		it = m_active[static_cast<int>(vfx_type)].erase(it);
	}
}

void CVFXManager::Update()
{
	for (int i = 0; i < m_pool_sizes.size(); i++)
	{
		for (auto it = m_active[i].begin(); it != m_active[i].end(); )
		{
			if ((*it)->GetPlayState() == CSprite::PS_STOP)
			{
				m_inactive[static_cast<int>((*it)->GetVFXType())].push_back(*it);
				it = m_active[static_cast<int>((*it)->GetVFXType())].erase(it);
				continue;
			}
			(*it)->Move(CVector3D(0, (*it)->GetVelocity(), 0));
			(*it)->Update();
			it++;
		}
	}
}

void CVFXManager::Draw()
{
	for (int i = 0; i < m_pool_sizes.size(); i++)
	{
		for (auto it = m_active[i].begin(); it != m_active[i].end(); it++)
		{
			(*it)->Draw();
		}
	}
}
