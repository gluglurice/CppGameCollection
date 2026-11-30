#include "Key.h"

CKey::CKey() {}

CKey::CKey(CVector3D center, CVector3D position_logic, CVector3D position_render, CVector3D rotation, CVector3D scale, int tile_size, Direction direction, float velocity, State state, CActor::SpritesMap sprites, int id, Type type, string name, int hp, int mp, int atk, int def, KeyType key_type)
	: CItem(center, position_logic, position_render, rotation, scale, tile_size, direction, velocity, state, sprites, id, type, name, hp, mp, atk, def), m_key_type(key_type) {
}

CKey::~CKey() {}

GET_SET_FUN_DEFINE(CKey::KeyType, CKey, m_key_type, KeyType)
