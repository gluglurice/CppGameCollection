#include "MapFC.h"

#include <fstream>

#include "Game.h"
#include "Door.h"
#include "DoorFC.h"
#include "Item.h"
#include "ItemFC.h"
#include "Key.h"
#include "Potion.h"
#include "Equipment.h"
#include "Character.h"
#include "CharacterFC.h"

map<CMap::MapElem, int> CMapFC::m_map_elem_to_item_id;
map<CMap::MapElem, int> CMapFC::m_map_elem_to_character_type;

CMapFC::CMapFC()
{
	TiXmlDocument xml_doc;

	if (!xml_doc.LoadFile(CGame::GAME_INI_PATH.c_str()))
	{
		cerr << "打开XML文件失败：" << CGame::GAME_INI_PATH << endl;
		return;
	}

	TiXmlElement* xml_root = xml_doc.RootElement();
	TiXmlElement* xml_maps = xml_root->FirstChildElement("maps");

	int tile_size;
	float scale;
	xml_maps->QueryIntAttribute("tile_size", &tile_size);
	xml_maps->QueryFloatAttribute("scale", &scale);

	for (TiXmlElement* xml_elem = xml_maps->FirstChildElement("elems")->FirstChildElement("elem"); xml_elem; xml_elem = xml_elem->NextSiblingElement("elem"))
	{
		CMap::MapElem elem_type;
		Image elem_img;
		int item_id = 0;
		int character_type = 0;

		xml_elem->QueryIntAttribute("type", reinterpret_cast<int*>(&elem_type));
		string elem_img_path = xml_elem->Attribute("img_path");

		xml_elem->QueryIntAttribute("item_id", &item_id);
		if (item_id != 0)
		{
			m_map_elem_to_item_id[elem_type] = item_id;
			continue;
		}

		xml_elem->QueryIntAttribute("character_type", &character_type);
		if (character_type != 0)
		{
			m_map_elem_to_character_type[elem_type] = character_type;
			continue;
		}

		if (elem_img_path.empty())
		{
			continue;
		}

		wstring elem_img_path_w(elem_img_path.begin(), elem_img_path.end());
		CGraphic::GetInstance()->LoadTex(elem_img_path_w.c_str(), elem_img);
		m_elem_imgs_map[elem_type] = elem_img;
	}

	int level = 0;
	for (TiXmlElement* xml_map = xml_maps->FirstChildElement("map"); xml_map; xml_map = xml_map->NextSiblingElement("map"))
	{
		CMap* map_origin;
		CMap* map;

		int row;
		int col;
		CVector3D start_position_logic(0.0f, 0.0f, 0.0f);
		CVector3D end_position_logic(0.0f, 0.0f, 0.0f);
		string src_txt_path = xml_map->Attribute("src_txt_path");

		/* 根据 txt 读取地图地形数据 */
		ifstream in_file(src_txt_path, ios::in);
		if (!in_file)
		{
			cerr << "打开地图文件失败：" << src_txt_path << endl;
			return;
		}
		in_file >> col >> row >> start_position_logic.x >> start_position_logic.y >> end_position_logic.x >> end_position_logic.y;

		vector<vector<vector<CMap::MapElem>>> map_vals(
			static_cast<int>(CMap::Layer::L_COUNT),vector<vector<CMap::MapElem>>(
				row, vector<CMap::MapElem>(
					col, CMap::ME_EMPTY)));

		CMap::ObjectsMap objects;
		CVector3D object_position_logic(0.0f, 0.0f, 0.0f);

		for (int layer = 0; layer < static_cast<int>(CMap::Layer::L_COUNT); layer++)
		{
			for (int r = 0; r < row; r++)
			{
				for (int c = 0; c < col; c++)
				{
					int elem_val;
					in_file >> elem_val;
					map_vals[layer][r][c] = static_cast<CMap::MapElem>(elem_val);

					switch (elem_val)
					{
						/* 门 */
					case CMap::ME_OBJ_DOOR_SINGLE_OPEN:
					case CMap::ME_OBJ_DOOR_DOUBLE_LEFT_OPEN:
					case CMap::ME_OBJ_DOOR_DOUBLE_RIGHT_OPEN:
					case CMap::ME_OBJ_DOOR_WHITE_SINGLE_OPEN:
					case CMap::ME_OBJ_DOOR_WHITE_DOUBLE_LEFT_OPEN:
					case CMap::ME_OBJ_DOOR_WHITE_DOUBLE_RIGHT_OPEN:
					case CMap::ME_OBJ_DOOR_BLUE_SINGLE_CLOSED:
					case CMap::ME_OBJ_DOOR_BLUE_DOUBLE_LEFT_CLOSED:
					case CMap::ME_OBJ_DOOR_BLUE_DOUBLE_RIGHT_CLOSED:
					case CMap::ME_OBJ_DOOR_RED_SINGLE_CLOSED:
					case CMap::ME_OBJ_DOOR_RED_DOUBLE_LEFT_CLOSED:
					case CMap::ME_OBJ_DOOR_RED_DOUBLE_RIGHT_CLOSED:
					case CMap::ME_OBJ_DOOR_WHITE_SINGLE_CLOSED:
					case CMap::ME_OBJ_DOOR_WHITE_DOUBLE_LEFT_CLOSED:
					case CMap::ME_OBJ_DOOR_WHITE_DOUBLE_RIGHT_CLOSED:
					case CMap::ME_OBJ_DOOR_YELLOW_SINGLE_CLOSED:
					case CMap::ME_OBJ_DOOR_YELLOW_DOUBLE_LEFT_CLOSED:
					case CMap::ME_OBJ_DOOR_YELLOW_DOUBLE_RIGHT_CLOSED:
					{
						CDoor::Type type = CDoor::T_SINGLE;
						CDoor::Color color = CDoor::C_BLUE;
						bool is_open = false;

						switch (elem_val)
						{
						case CMap::ME_OBJ_DOOR_SINGLE_OPEN:
						case CMap::ME_OBJ_DOOR_WHITE_SINGLE_OPEN:
						case CMap::ME_OBJ_DOOR_BLUE_SINGLE_CLOSED:
						case CMap::ME_OBJ_DOOR_RED_SINGLE_CLOSED:
						case CMap::ME_OBJ_DOOR_WHITE_SINGLE_CLOSED:
						case CMap::ME_OBJ_DOOR_YELLOW_SINGLE_CLOSED:
							type = CDoor::T_SINGLE;
							break;
						case CMap::ME_OBJ_DOOR_DOUBLE_LEFT_OPEN:
						case CMap::ME_OBJ_DOOR_WHITE_DOUBLE_LEFT_OPEN:
						case CMap::ME_OBJ_DOOR_BLUE_DOUBLE_LEFT_CLOSED:
						case CMap::ME_OBJ_DOOR_RED_DOUBLE_LEFT_CLOSED:
						case CMap::ME_OBJ_DOOR_WHITE_DOUBLE_LEFT_CLOSED:
						case CMap::ME_OBJ_DOOR_YELLOW_DOUBLE_LEFT_CLOSED:
							type = CDoor::T_DOUBLE_LEFT;
							break;
						case CMap::ME_OBJ_DOOR_DOUBLE_RIGHT_OPEN:
						case CMap::ME_OBJ_DOOR_WHITE_DOUBLE_RIGHT_OPEN:
						case CMap::ME_OBJ_DOOR_BLUE_DOUBLE_RIGHT_CLOSED:
						case CMap::ME_OBJ_DOOR_RED_DOUBLE_RIGHT_CLOSED:
						case CMap::ME_OBJ_DOOR_WHITE_DOUBLE_RIGHT_CLOSED:
						case CMap::ME_OBJ_DOOR_YELLOW_DOUBLE_RIGHT_CLOSED:
							type = CDoor::T_DOUBLE_RIGHT;
							break;
						}

						switch (elem_val)
						{
						case CMap::ME_OBJ_DOOR_BLUE_SINGLE_CLOSED:
						case CMap::ME_OBJ_DOOR_BLUE_DOUBLE_LEFT_CLOSED:
						case CMap::ME_OBJ_DOOR_BLUE_DOUBLE_RIGHT_CLOSED:
							color = CDoor::C_BLUE;
							break;
						case CMap::ME_OBJ_DOOR_RED_SINGLE_CLOSED:
						case CMap::ME_OBJ_DOOR_RED_DOUBLE_LEFT_CLOSED:
						case CMap::ME_OBJ_DOOR_RED_DOUBLE_RIGHT_CLOSED:
							color = CDoor::C_RED;
							break;
						case CMap::ME_OBJ_DOOR_WHITE_SINGLE_OPEN:
						case CMap::ME_OBJ_DOOR_WHITE_DOUBLE_LEFT_OPEN:
						case CMap::ME_OBJ_DOOR_WHITE_DOUBLE_RIGHT_OPEN:
						case CMap::ME_OBJ_DOOR_WHITE_SINGLE_CLOSED:
						case CMap::ME_OBJ_DOOR_WHITE_DOUBLE_LEFT_CLOSED:
						case CMap::ME_OBJ_DOOR_WHITE_DOUBLE_RIGHT_CLOSED:
							color = CDoor::C_WHITE;
							break;
						case CMap::ME_OBJ_DOOR_YELLOW_SINGLE_CLOSED:
						case CMap::ME_OBJ_DOOR_YELLOW_DOUBLE_LEFT_CLOSED:
						case CMap::ME_OBJ_DOOR_YELLOW_DOUBLE_RIGHT_CLOSED:
							color = CDoor::C_YELLOW;
							break;
						}

						switch (elem_val)
						{
						case CMap::ME_OBJ_DOOR_SINGLE_OPEN:
						case CMap::ME_OBJ_DOOR_DOUBLE_LEFT_OPEN:
						case CMap::ME_OBJ_DOOR_DOUBLE_RIGHT_OPEN:
						case CMap::ME_OBJ_DOOR_WHITE_SINGLE_OPEN:
						case CMap::ME_OBJ_DOOR_WHITE_DOUBLE_LEFT_OPEN:
						case CMap::ME_OBJ_DOOR_WHITE_DOUBLE_RIGHT_OPEN:
							is_open = true;
							break;
						}

						object_position_logic = CVector3D(static_cast<float>(c), static_cast<float>(r), 0.0f);
						objects[object_position_logic] = CDoorFC::GetInstance()->CreateDoor(object_position_logic, type, color, is_open);
						CDoor* door = dynamic_cast<CDoor*>(objects[object_position_logic]);

						if (is_open)
						{
							door->UpdateState(CActor::S_MOVE, door->GetDirection());
							door->Open();
						}
						break;
					}

						/* 物品 */
					case CMap::ME_OBJ_ITEM_KEY_BLUE:
					case CMap::ME_OBJ_ITEM_KEY_RED:
					case CMap::ME_OBJ_ITEM_KEY_WHITE:
					case CMap::ME_OBJ_ITEM_KEY_YELLOW:
					case CMap::ME_OBJ_ITEM_POTION_HEAL:
					case CMap::ME_OBJ_ITEM_POTION_MANA:
					case CMap::ME_OBJ_ITEM_POTION_BUFF_ATK:
					case CMap::ME_OBJ_ITEM_POTION_BUFF_DEF:
					case CMap::ME_OBJ_ITEM_EQUIP_SWORD:
					case CMap::ME_OBJ_ITEM_EQUIP_SHIELD:
						object_position_logic = CVector3D(static_cast<float>(c), static_cast<float>(r), 0.0f);
						objects[object_position_logic] = CItemFC::GetInstance()->CreateItem(object_position_logic, m_map_elem_to_item_id[static_cast<CMap::MapElem>(elem_val)]);
						break;

						/* 怪物 */
					case CMap::ME_OBJ_MONSTER_SKELETON_1:
					case CMap::ME_OBJ_MONSTER_SKELETON_2:
					case CMap::ME_OBJ_MONSTER_SKELETON_3:
					case CMap::ME_OBJ_MONSTER_SKELETON_4:
						object_position_logic = CVector3D(static_cast<float>(c), static_cast<float>(r), 0.0f);
						objects[object_position_logic] = CCharacterFC::GetInstance()->CreateCharacter(object_position_logic, CCharacter::C_ENEMY, static_cast<CCharacter::Type>(m_map_elem_to_character_type[static_cast<CMap::MapElem>(elem_val)]));
						break;
					}
				}
			}
		}

		map_origin = new CMap(level, col, row, tile_size, scale, map_vals, start_position_logic, end_position_logic, objects);
		map = new CMap(level, col, row, tile_size, scale, map_vals, start_position_logic, end_position_logic, objects);

		m_level_maps_origin.push_back(map_origin);
		m_level_maps.push_back(map);
		level++;
	}
}

CMapFC::~CMapFC()
{
	m_elem_imgs_map.clear();

	for (auto& map : m_level_maps_origin)
	{
		delete map;
	}
	m_level_maps_origin.clear();

	for (auto& map : m_level_maps)
	{
		delete map;
	}
	m_level_maps.clear();
}

Image CMapFC::GetElemImg(CMap::MapElem elem)
{
	return m_elem_imgs_map[elem];
}

CMap* CMapFC::GetLevelMap(int level)
{
	return m_level_maps[level];
}

int CMapFC::GetLevelCount()
{
	return static_cast<int>(m_level_maps.size());
}
