#include "Equipment.h"

CEquipment::CEquipment() {}

CEquipment::CEquipment(CVector3D center, CVector3D position_logic, CVector3D position_render, CVector3D rotation, CVector3D scale, int tile_size, Direction direction, float velocity, State state, CActor::SpritesMap sprites, Type type, EquipType equip_type, EquipSubType equip_sub_type)
	: CItem(center, position_logic, position_render, rotation, scale, tile_size, direction, velocity, state, sprites, type), m_equip_type(equip_type), m_equip_sub_type(equip_sub_type) {}

CEquipment::~CEquipment() {}

GET_SET_FUN_DEFINE(CEquipment::EquipType, CEquipment, m_equip_type, EquipType)
GET_SET_FUN_DEFINE(CEquipment::EquipSubType, CEquipment, m_equip_sub_type, EquipSubType)
