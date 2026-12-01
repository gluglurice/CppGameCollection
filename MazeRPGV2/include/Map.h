#pragma once

#include <Utils.h>
#include <Sprite.h>
#include <Graphic.h>
#include <Vector3D.h>

class CActor;

class CMap
{
public:
	enum Layer
	{
		L_TERRAIN,
		L_ENV_BG,
		L_OBJ,
		L_ENV_FG,
		L_COUNT,
	};

	enum MapElem
	{
		ME_EMPTY = 0,

		/* 地形 可行走 */
		ME_TERRAIN_37 = 37,
		ME_TERRAIN_38 = 38,
		ME_TERRAIN_39 = 39,
		ME_TERRAIN_40 = 40,
		ME_TERRAIN_49 = 49,

		/* 环境背景 不可行走 */
		ME_ENV_BG_1 = 1,
		ME_ENV_BG_2 = 2,
		ME_ENV_BG_3 = 3,
		ME_ENV_BG_4 = 4,
		ME_ENV_BG_5 = 5,
		ME_ENV_BG_6 = 6,

		ME_ENV_BG_14 = 14,
		ME_ENV_BG_15 = 15,
		ME_ENV_BG_16 = 16,
		ME_ENV_BG_17 = 17,
		ME_ENV_BG_18 = 18,

		ME_ENV_BG_26 = 26,
		ME_ENV_BG_27 = 27,
		ME_ENV_BG_28 = 28,
		ME_ENV_BG_29 = 29,
		ME_ENV_BG_30 = 30,

		ME_ENV_BG_41 = 41,

		ME_ENV_BG_58 = 58,
		ME_ENV_BG_60 = 60,

		/* 环境前景 不可行走 */
		ME_ENV_FG_56 = 56,
		ME_ENV_FG_68 = 68,
		ME_ENV_FG_69 = 69,
		ME_ENV_FG_82 = 82,

		/* 门 可行走 */
		ME_ENV_FG_DOOR_WALL_1 = 133,
		ME_ENV_FG_DOOR_WALL_2 = 134,

		ME_ENV_FG_DOOR_WALL_EXIT_1 = 427,
		ME_ENV_FG_DOOR_WALL_EXIT_2 = 428,

		ME_OBJ_DOOR_SINGLE_OPEN = 10,
		ME_OBJ_DOOR_DOUBLE_LEFT_OPEN = 11,
		ME_OBJ_DOOR_DOUBLE_RIGHT_OPEN = 12,

		ME_OBJ_DOOR_WHITE_SINGLE_OPEN = 172,
		ME_OBJ_DOOR_WHITE_DOUBLE_LEFT_OPEN = 173,
		ME_OBJ_DOOR_WHITE_DOUBLE_RIGHT_OPEN = 174,

		/* 门 不可行走 */
		ME_OBJ_DOOR_BLUE_SINGLE_CLOSED = 139,
		ME_OBJ_DOOR_BLUE_DOUBLE_LEFT_CLOSED = 140,
		ME_OBJ_DOOR_BLUE_DOUBLE_RIGHT_CLOSED = 141,

		ME_OBJ_DOOR_RED_SINGLE_CLOSED = 151,
		ME_OBJ_DOOR_RED_DOUBLE_LEFT_CLOSED = 152,
		ME_OBJ_DOOR_RED_DOUBLE_RIGHT_CLOSED = 153,

		ME_OBJ_DOOR_WHITE_SINGLE_CLOSED = 163,
		ME_OBJ_DOOR_WHITE_DOUBLE_LEFT_CLOSED = 164,
		ME_OBJ_DOOR_WHITE_DOUBLE_RIGHT_CLOSED = 165,

		ME_OBJ_DOOR_YELLOW_SINGLE_CLOSED = 175,
		ME_OBJ_DOOR_YELLOW_DOUBLE_LEFT_CLOSED = 176,
		ME_OBJ_DOOR_YELLOW_DOUBLE_RIGHT_CLOSED = 177,

		/* 物品 */
		ME_OBJ_ITEM_KEY_BLUE = 136,
		ME_OBJ_ITEM_KEY_RED = 137,
		ME_OBJ_ITEM_KEY_WHITE = 135,
		ME_OBJ_ITEM_KEY_YELLOW = 138,

		ME_OBJ_ITEM_POTION_HEAL = 116,
		ME_OBJ_ITEM_POTION_MANA = 117,
		ME_OBJ_ITEM_POTION_BUFF_ATK = 115,
		ME_OBJ_ITEM_POTION_BUFF_DEF = 114,

		ME_OBJ_ITEM_EQUIP_SWORD = 104,
		ME_OBJ_ITEM_EQUIP_SHIELD = 103,

		/* 怪物 */
		ME_OBJ_MONSTER_SKELETON_1 = 187,
		ME_OBJ_MONSTER_SKELETON_2 = 191,
		ME_OBJ_MONSTER_SKELETON_3 = 195,
		ME_OBJ_MONSTER_SKELETON_4 = 199,
	};

	using ObjectsMap = map<CVector3D, CActor*>;

GET_SET_FUN_DECLAR(int, m_level, Level)
GET_SET_FUN_DECLAR(int, m_width, Width)
GET_SET_FUN_DECLAR(int, m_height, Height)
GET_SET_FUN_DECLAR(int, m_tile_size, TileSize)
GET_SET_FUN_DECLAR(float, m_scale, Scale)
GET_SET_FUN_DECLAR(vector<vector<vector<MapElem>>>, m_map, Map)
GET_SET_FUN_DECLAR(CVector3D, m_start_position_logic, StartPositionLogic)
GET_SET_FUN_DECLAR(CVector3D, m_end_position_logic, EndPositionLogic)
GET_SET_FUN_DECLAR(ObjectsMap, m_objects, Objects)

public:
	CMap();
	CMap(int level, int width, int height, int tile_size, float scale, vector<vector<vector<MapElem>>>& map, CVector3D start_position_logic, CVector3D end_position_logic, ObjectsMap objects);
	~CMap();

	bool IsWalkable(CVector3D position_logic);
	void OpenDoorRender(CVector3D position_logic);
	void OpenDoorLogic(CVector3D position_logic);
	void RemoveObj(CVector3D position_logic);
	void Draw(Layer layer);
	void DrawObjects();
};
