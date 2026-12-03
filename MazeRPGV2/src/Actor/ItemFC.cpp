#include "ItemFC.h"

#include "Game.h"
#include "Key.h"
#include "Potion.h"
#include "Equipment.h"

CItemFC::CItemFC()
{
	TiXmlDocument xml_doc;

	if (!xml_doc.LoadFile(CGame::GAME_INI_PATH.c_str()))
	{
		cerr << "打开XML文件失败：" << CGame::GAME_INI_PATH << endl;
		return;
	}

	TiXmlElement* xml_root = xml_doc.RootElement();

	TiXmlElement* xml_items = xml_root->FirstChildElement("items");
	for (TiXmlElement* xml_item = xml_items->FirstChildElement("item"); xml_item; xml_item = xml_item->NextSiblingElement("item"))
	{
		float scale;
		int tile_size;
		int id;
		CItem::Type type;
		string name;
		int hp;
		int mp;
		int atk;
		int def;

		xml_item->QueryFloatAttribute("scale", &scale);
		xml_item->QueryIntAttribute("tile_size", &tile_size);
		xml_item->QueryIntAttribute("id", &id);
		xml_item->QueryIntAttribute("type", reinterpret_cast<int*>(&type));
		name = xml_item->Attribute("name");
		xml_item->QueryIntAttribute("hp", &hp);
		xml_item->QueryIntAttribute("mp", &mp);
		xml_item->QueryIntAttribute("atk", &atk);
		xml_item->QueryIntAttribute("def", &def);

		float velocity = 0.0f;
		CVector3D center(tile_size / 2.0f, tile_size / 2.0f, 0);
		CVector3D position_logic(0.0f, 0.0f, 0.0f);
		CVector3D position_render(0.0f, 0.0f, 0.0f);
		CVector3D rotation(0.0f, 0.0f, 0.0f);
		CVector3D scale_vec(scale, scale, 1.0f);

		map<int, CSprite*> sprites;
		map<wstring, shared_ptr<Image>> img_map;

		for (TiXmlElement* xml_sprite = xml_item->FirstChildElement("sprite"); xml_sprite; xml_sprite = xml_sprite->NextSiblingElement("sprite"))
		{
			CActor::State sprite_state;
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
			int sprite_index = static_cast<int>(sprite_state) * CActor::D_COUNT + static_cast<int>(direction);
			sprites[sprite_index] = new CSprite(img, row_num, col_num, center, position_render, rotation, scale_vec, direction, read_mode, play_row, play_col, frame_terminal, cycle_terminal);
		}

		switch (type)
		{
		case CItem::T_KEY:
		{
			int key_type;
			xml_item->QueryIntAttribute("key_type", &key_type);
			m_item_map[id] = new CKey(center, position_logic, position_render, rotation, scale_vec, tile_size, CActor::D_DOWN, velocity, CActor::S_STILL, sprites, id, type, name, hp, mp, atk, def, static_cast<CKey::KeyType>(key_type));
			break;
		}
		case CItem::T_POTION:
		{
			int potion_type;
			xml_item->QueryIntAttribute("potion_type", &potion_type);
			m_item_map[id] = new CPotion(center, position_logic, position_render, rotation, scale_vec, tile_size, CActor::D_DOWN, velocity, CActor::S_STILL, sprites, id, type, name, hp, mp, atk, def, static_cast<CPotion::PotionType>(potion_type));
			break;
		}
		case CItem::T_EQUIP:
		{
			int equip_type;
			xml_item->QueryIntAttribute("equip_type", &equip_type);
			m_item_map[id] = new CEquipment(center, position_logic, position_render, rotation, scale_vec, tile_size, CActor::D_DOWN, velocity, CActor::S_STILL, sprites, id, type, name, hp, mp, atk, def, static_cast<CEquipment::EquipType>(equip_type));
			break;
		}
		}
	}
}

CItemFC::~CItemFC()
{
	for (auto& pair : m_item_map)
	{
		if (pair.second)
		{
			pair.second->Destroy();
		}
	}
	m_item_map.clear();
}

CItem* CItemFC::CreateItem(CVector3D position_logic, int id)
{
	CItem* item = m_item_map[id];
	CActor::SpritesMap new_sprites;

	for (auto& pair : item->GetSprites())
	{
		new_sprites[pair.first] = new CSprite(pair.second->GetImg(), pair.second->GetRowNum(), pair.second->GetColNum(), pair.second->GetCenter(), pair.second->GetPosition(), pair.second->GetRotation(), pair.second->GetScale(), pair.second->GetDirection(), pair.second->GetReadMode(), pair.second->GetPlayRow(), pair.second->GetPlayCol(), pair.second->GetFrameTerminal(), pair.second->GetCycleTerminal());
	}

	CVector3D position_render = position_logic * CGame::MAP_TILE_SIZE + CVector3D(CGame::MAP_TILE_SIZE / 2.0f, CGame::MAP_TILE_SIZE / 2.0f, 0.0f);
	
	switch (item->GetType())
	{
	case CItem::T_KEY:
	{
		CKey* key = dynamic_cast<CKey*>(item);
		return new CKey(item->GetCenter(), position_logic, position_render, item->GetRotation(), item->GetScale(), item->GetTileSize(), item->GetDirection(), item->GetVelocity(), item->GetState(), new_sprites, id, item->GetType(), item->GetName(), item->GetHP(), item->GetMP(), item->GetAtk(), item->GetDef(), key->GetKeyType());
	}
	case CItem::T_POTION:
	{
		CPotion* potion = dynamic_cast<CPotion*>(item);
		return new CPotion(item->GetCenter(), position_logic, position_render, item->GetRotation(), item->GetScale(), item->GetTileSize(), item->GetDirection(), item->GetVelocity(), item->GetState(), new_sprites, id, item->GetType(), item->GetName(), item->GetHP(), item->GetMP(), item->GetAtk(), item->GetDef(), potion->GetPotionType());
	}
	case CItem::T_EQUIP:
	{
		CEquipment* equip = dynamic_cast<CEquipment*>(item);
		return new CEquipment(item->GetCenter(), position_logic, position_render, item->GetRotation(), item->GetScale(), item->GetTileSize(), item->GetDirection(), item->GetVelocity(), item->GetState(), new_sprites, id, item->GetType(), item->GetName(), item->GetHP(), item->GetMP(), item->GetAtk(), item->GetDef(), equip->GetEquipType());
	}
	}
	return nullptr;
}
