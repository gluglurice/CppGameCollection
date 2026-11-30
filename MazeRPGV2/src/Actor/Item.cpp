#include "Item.h"

CItem::CItem() {}

CItem::CItem(CVector3D center, CVector3D position_logic, CVector3D position_render, CVector3D rotation, CVector3D scale, int tile_size, Direction direction, float velocity, State state, CActor::SpritesMap sprites, int id, Type type, string name, int hp, int mp, int atk, int def)
	: CActor(center, position_logic, position_render, rotation, scale, tile_size, direction, velocity, state, sprites), m_id(id), m_type(type), m_name(name), m_hp(hp), m_mp(mp), m_atk(atk), m_def(def) {}

CItem::~CItem() {}

GET_SET_FUN_DEFINE(int, CItem, m_id, ID)
GET_SET_FUN_DEFINE(CItem::Type, CItem, m_type, Type)
GET_SET_FUN_DEFINE(string, CItem, m_name, Name)
GET_SET_FUN_DEFINE(int, CItem, m_hp, HP)
GET_SET_FUN_DEFINE(int, CItem, m_mp, MP)
GET_SET_FUN_DEFINE(int, CItem, m_atk, Atk)
GET_SET_FUN_DEFINE(int, CItem, m_def, Def)
