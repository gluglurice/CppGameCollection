#include "ShipManager.h"

#include "Game.h"

map<CShip::EShipType, unique_ptr<CShip>> CShipManager::m_ship_map;

CShipManager::CShipManager()
{
	InitAssets();
}

void CShipManager::Expand(int new_pool_size, CShip::EShipType ship_type)
{
	if (new_pool_size <= m_pool_sizes[static_cast<int>(ship_type)])
	{
		return;
	}

	for (int i = m_pool_sizes[static_cast<int>(ship_type)]; i < new_pool_size; i++)
	{
		int ship_type_index = static_cast<int>(ship_type);
		CShip* ship = m_ship_map[ship_type].get();
		map<int, unique_ptr<CSprite>> new_sprites;
		for (auto& pair : ship->GetSprites())
		{
			new_sprites[pair.first] = make_unique<CSprite>(pair.second->GetImg(), pair.second->GetRowNum(), pair.second->GetColNum(), pair.second->GetCenter(), pair.second->GetPosition(), pair.second->GetRotation(), pair.second->GetScale(), pair.second->GetDirection(), pair.second->GetReadMode(), pair.second->GetPlayRow(), pair.second->GetPlayCol(), pair.second->GetFrameTerminal(), pair.second->GetCycleTerminal());
		}
		m_pools[ship_type_index].push_back(make_unique<CShip>(ship->GetCenter(), ship->GetPosition(), ship->GetRotation(), ship->GetScale(), ship->GetWidth(), ship->GetHeight(), ship->GetVelocity(), new_sprites, 0, CShip::SC_PLAYER, ship_type, ship->GetHP(), ship->GetMaxHP(), ship->GetMP(), ship->GetMaxMP(), ship->GetAtk(), ship->GetFiringRate(), ship->GetDef(), ship->GetShield(), ship->GetBulletType()));
		m_inactive[ship_type_index].push_back(m_pools[ship_type_index].back().get());
	}
	m_pool_sizes[static_cast<int>(ship_type)] = new_pool_size;
}

void CShipManager::ExpandAll(int new_pool_size)
{
	for (int i = 0; i < m_pool_sizes.size(); i++)
	{
		Expand(new_pool_size, static_cast<CShip::EShipType>(i));
	}
}

void CShipManager::InitAssets()
{
	TiXmlDocument xml_doc;
	if (!xml_doc.LoadFile(GAME_INI_PATH))
	{
		cerr << "读取XML文件失败：" << GAME_INI_PATH << endl;
		return;
	}

	TiXmlElement* xml_root = xml_doc.RootElement();
	TiXmlElement* xml_ships = xml_root->FirstChildElement("Ships");
	for (TiXmlElement* xml_ship = xml_ships->FirstChildElement("Ship"); xml_ship; xml_ship = xml_ship->NextSiblingElement("Ship"))
	{
		int width;
		int height;
		CShip::EShipType type;
		int max_hp;
		int max_mp;
		int atk;
		int def;
		int shield;
		CShip::EBulletType bullet_type;
		float scale;
		float velocity;
		float firing_rate;

		xml_ship->QueryIntAttribute("width", &width);
		xml_ship->QueryIntAttribute("height", &height);
		xml_ship->QueryFloatAttribute("scale", &scale);
		xml_ship->QueryFloatAttribute("velocity", &velocity);
		xml_ship->QueryIntAttribute("type", reinterpret_cast<int*>(&type));
		xml_ship->QueryIntAttribute("max_hp", &max_hp);
		xml_ship->QueryIntAttribute("max_mp", &max_mp);
		xml_ship->QueryIntAttribute("atk", &atk);
		xml_ship->QueryFloatAttribute("firing_rate", &firing_rate);
		xml_ship->QueryIntAttribute("def", &def);
		xml_ship->QueryIntAttribute("shield", &shield);
		xml_ship->QueryIntAttribute("bullet_type", reinterpret_cast<int*>(&bullet_type));

		CVector3D center(width / 2.0f, height / 2.0f, 0);
		CVector3D position(0.0f, 0.0f, 0.0f);
		CVector3D rotation(0.0f, 0.0f, 0.0f);
		CVector3D scale_vec(scale, scale, 1.0f);

		map<int, unique_ptr<CSprite>> sprites_map;
		map<wstring, shared_ptr<Image>> img_map;

		for (TiXmlElement* xml_sprite = xml_ship->FirstChildElement("sprite"); xml_sprite; xml_sprite = xml_sprite->NextSiblingElement("sprite"))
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
		m_ship_map[type] = make_unique<CShip>(center, position, rotation, scale_vec,	 width, height, velocity, sprites_map, 0, CShip::SC_PLAYER, type, max_hp, max_hp, max_mp, max_mp, atk, firing_rate, def, shield, bullet_type);
	}
}

void CShipManager::InitPool()
{
	TiXmlDocument xml_doc;
	if (!xml_doc.LoadFile(GAME_INI_PATH))
	{
		cerr << "读取游戏配置文件失败：" << GAME_INI_PATH << endl;
		return;
	}

	TiXmlElement* xml_root = xml_doc.RootElement();
	TiXmlElement* xml_ships = xml_root->FirstChildElement("Ships");

	int pool_size = 0;
	xml_ships->QueryIntAttribute("pool_size", &pool_size);

	m_pool_sizes = vector<int>(CShip::EShipType::ST_COUNT, 0);
	m_pools = vector<vector<unique_ptr<CShip>>>(CShip::EShipType::ST_COUNT);
	m_active = vector<list<CShip*>>(CShip::EShipType::ST_COUNT);
	m_inactive = vector<list<CShip*>>(CShip::EShipType::ST_COUNT);

	ExpandAll(pool_size);
}

unique_ptr<CShip> CShipManager::CreateShip(const CVector3D& position, CShip::EShipCamp ship_camp, CShip::EShipType ship_type)
{
	CShip* ship = m_ship_map[ship_type].get();
	CActor::SpritesMap new_sprites;

	for (auto& pair : ship->GetSprites())
	{
		new_sprites[pair.first] = make_unique<CSprite>(pair.second->GetImg(), pair.second->GetRowNum(), pair.second->GetColNum(), pair.second->GetCenter(), pair.second->GetPosition(), pair.second->GetRotation(), pair.second->GetScale(), pair.second->GetDirection(), pair.second->GetReadMode(), pair.second->GetPlayRow(), pair.second->GetPlayCol(), pair.second->GetFrameTerminal(), pair.second->GetCycleTerminal());
	}

	return make_unique<CShip>(ship->GetCenter(), position, ship->GetRotation(), ship->GetScale(), ship->GetWidth(), ship->GetHeight(), ship->GetVelocity(), new_sprites, 0, ship_camp, ship_type, ship->GetMaxHP(), ship->GetMaxHP(), ship->GetMaxMP(), ship->GetMaxMP(), ship->GetAtk(), ship->GetFiringRate(), ship->GetDef(), ship->GetShield(), ship->GetBulletType());
}

void CShipManager::CreateObstacles(const CVector3D& position, CShip::EShipCamp ship_camp, CShip::EShipType ship_type)
{

}

void CShipManager::Update()
{

}

void CShipManager::Draw()
{
	for (int i = 0; i < m_pool_sizes.size(); i++)
	{
		for (auto it = m_active[i].begin(); it != m_active[i].end(); it++)
		{
			(*it)->Draw();
		}
	}
}
