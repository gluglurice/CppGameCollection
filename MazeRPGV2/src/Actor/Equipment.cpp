#include "Equipment.h"

CEquipment::CEquipment() {}

CEquipment::CEquipment(CVector3D center, CVector3D position_logic, CVector3D position_render, CVector3D rotation, CVector3D scale, int tile_size, Direction direction, float velocity, State state, CActor::SpritesMap sprites, int id, Type type, string name, int hp, int mp, int atk, int def, EquipType equip_type)
	: CItem(center, position_logic, position_render, rotation, scale, tile_size, direction, velocity, state, sprites, id, type, name, hp, mp, atk, def), m_equip_type(equip_type) {}

CEquipment::~CEquipment() {}

GET_SET_FUN_DEFINE(CEquipment::EquipType, CEquipment, m_equip_type, EquipType)
