#include "Drug.h"

CDrug::CDrug() {}

CDrug::CDrug(CVector3D center, CVector3D position_logic, CVector3D position_render, CVector3D rotation, CVector3D scale, int tile_size, Direction direction, float velocity, State state, CActor::SpritesMap sprites, DrugType drug_type)
	: CItem(center, position_logic, position_render, rotation, scale, tile_size, direction, velocity, state, sprites, Type::T_DRUG), m_drug_type(drug_type) {}

CDrug::~CDrug() {}

GET_SET_FUN_DEFINE(CDrug::DrugType, CDrug, m_drug_type, DrugType)
