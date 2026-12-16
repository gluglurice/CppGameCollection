#include "ShipManager.h"

#include "Game.h"

map<CShip::EShipType, unique_ptr<CShip>> CShipManager::m_ship_map;

CShipManager::CShipManager()
{
	InitAssets();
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
		int is_operable;
		int width;
		int height;
		float scale;
		float velocity;
		CShip::EShipType type;
		int max_hp;
		int max_mp;
		int atk;
		float firing_rate;
		int def;
		int shield;
		CShip::EBulletType bullet_type;

		xml_ship->QueryIntAttribute("operable", &is_operable);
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

		m_ship_map[type] = make_unique<CShip>(center, position, rotation, scale_vec, width, height, velocity, max_hp, max_hp, sprites_map, 0, CShip::SC_PLAYER, type, 0, max_mp, atk, firing_rate, def, shield, bullet_type);
		
		if (is_operable)
		{
			m_operable_ships.push_back(m_ship_map[type].get());
		}
	}
}

unique_ptr<CShip> CShipManager::Create(const CVector3D& position, CShip::EShipCamp ship_camp, CShip::EShipType ship_type)
{
	CShip* ship = m_ship_map[ship_type].get();

	CActor::SpritesMap new_sprites;
	for (auto& pair : ship->GetSprites())
	{
		new_sprites[pair.first] = make_unique<CSprite>(pair.second->GetImg(), pair.second->GetRowNum(), pair.second->GetColNum(), pair.second->GetCenter(), pair.second->GetPosition(), pair.second->GetRotation(), pair.second->GetScale(), pair.second->GetDirection(), pair.second->GetReadMode(), pair.second->GetPlayRow(), pair.second->GetPlayCol(), pair.second->GetFrameTerminal(), pair.second->GetCycleTerminal());
	}

	if (ship_camp == CShip::SC_ENEMY)
	{
		ship->SetRotation(CVector3D(0.0f, 0.0f, PI));
		for (auto& pair : new_sprites)
		{
			pair.second->SetRotation(CVector3D(0.0f, 0.0f, PI));
		}
	}

	return make_unique<CShip>(ship->GetCenter(), position, ship->GetRotation(), ship->GetScale(), ship->GetWidth(), ship->GetHeight(), ship->GetVelocity(), ship->GetHP(), ship->GetMaxHP(), new_sprites, 0, ship_camp, ship_type, ship->GetMP(), ship->GetMaxMP(), ship->GetAtk(), ship->GetFiringRate(), ship->GetDef(), ship->GetShield(), ship->GetBulletType());
}

unique_ptr<CShip> CShipManager::CreateOperableShip(const CVector3D& position, int ship_index)
{
	CShip* ship = m_operable_ships[ship_index];

	CActor::SpritesMap new_sprites;
	for (auto& pair : ship->GetSprites())
	{
		new_sprites[pair.first] = make_unique<CSprite>(pair.second->GetImg(), pair.second->GetRowNum(), pair.second->GetColNum(), pair.second->GetCenter(), pair.second->GetPosition(), pair.second->GetRotation(), pair.second->GetScale(), pair.second->GetDirection(), pair.second->GetReadMode(), pair.second->GetPlayRow(), pair.second->GetPlayCol(), pair.second->GetFrameTerminal(), pair.second->GetCycleTerminal());
	}

	return make_unique<CShip>(ship->GetCenter(), position, ship->GetRotation(), ship->GetScale(), ship->GetWidth(), ship->GetHeight(), ship->GetVelocity(), ship->GetHP(), ship->GetMaxHP(), new_sprites, 0, CShip::SC_PLAYER, ship->GetShipType(), ship->GetMP(), ship->GetMaxMP(), ship->GetAtk(), ship->GetFiringRate(), ship->GetDef(), ship->GetShield(), ship->GetBulletType());
}

int CShipManager::GetOperableShipCount()
{
	return static_cast<int>(m_operable_ships.size());
}
