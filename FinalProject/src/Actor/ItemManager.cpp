#include "ItemManager.h"

#include "Game.h"

std::map<CItem::EItemType, unique_ptr<CItem>> CItemManager::m_item_map;

CItemManager::CItemManager()
{
	InitAssets();
}

void CItemManager::InitAssets()
{
	TiXmlDocument xml_doc;
	if (!xml_doc.LoadFile(GAME_INI_PATH))
	{
		cerr << "读取XML文件失败：" << GAME_INI_PATH << endl;
		return;
	}

	TiXmlElement* xml_root = xml_doc.RootElement();
	TiXmlElement* xml_items = xml_root->FirstChildElement("Items");
	for (TiXmlElement* xml_item = xml_items->FirstChildElement("Item"); xml_item; xml_item = xml_item->NextSiblingElement("Item"))
	{
		int width;
		int height;
		float scale;
		float velocity;
		CItem::EItemType type;

		xml_item->QueryIntAttribute("width", &width);
		xml_item->QueryIntAttribute("height", &height);
		xml_item->QueryFloatAttribute("scale", &scale);
		xml_item->QueryFloatAttribute("velocity", &velocity);
		xml_item->QueryIntAttribute("type", reinterpret_cast<int*>(&type));

		CVector3D center(width / 2.0f, height / 2.0f, 0);
		CVector3D position(0.0f, 0.0f, 0.0f);
		CVector3D rotation(0.0f, 0.0f, 0.0f);
		CVector3D scale_vec(scale, scale, 1.0f);

		map<int, unique_ptr<CSprite>> sprites_map;
		map<wstring, shared_ptr<Image>> img_map;

		for (TiXmlElement* xml_sprite = xml_item->FirstChildElement("sprite"); xml_sprite; xml_sprite = xml_sprite->NextSiblingElement("sprite"))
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
		m_item_map[type] = make_unique<CItem>(center, position, rotation, scale_vec, width, height, velocity, 1, 1, sprites_map, 0, type);
	}
}

unique_ptr<CItem> CItemManager::Create(const CVector3D& position, CItem::EItemType item_type)
{
	CItem* item = m_item_map[item_type].get();
	CActor::SpritesMap new_sprites;

	for (auto& pair : item->GetSprites())
	{
		new_sprites[pair.first] = make_unique<CSprite>(pair.second->GetImg(), pair.second->GetRowNum(), pair.second->GetColNum(), pair.second->GetCenter(), pair.second->GetPosition(), pair.second->GetRotation(), pair.second->GetScale(), pair.second->GetDirection(), pair.second->GetReadMode(), pair.second->GetPlayRow(), pair.second->GetPlayCol(), pair.second->GetFrameTerminal(), pair.second->GetCycleTerminal());
	}

	return make_unique<CItem>(item->GetCenter(), position, item->GetRotation(), item->GetScale(), item->GetWidth(), item->GetHeight(), item->GetVelocity(), item->GetHP(), item->GetMaxHP(), new_sprites, 0, item_type);
}
