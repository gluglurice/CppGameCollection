#include "Character.h"

#include "Game.h"
#include "Map.h"
#include "Key.h"

CCharacter::CCharacter() {}

CCharacter::CCharacter(CVector3D center, CVector3D position_logic, CVector3D position_render, CVector3D rotation, CVector3D scale, int tile_size, Direction direction, float velocity, State state, CActor::SpritesMap sprites, Camp camp, Type type, string name, int max_hp, int max_mp, int atk, int def)
	: CActor(center, position_logic, position_render, rotation, scale, tile_size, direction, velocity, state, sprites), m_camp(camp), m_type(type), m_name(name), m_hp(max_hp), m_max_hp(max_hp), m_mp(max_mp), m_max_mp(max_mp), m_atk(atk), m_def(def)
{
	m_keys = {
		{ static_cast<int>(CKey::KT_BLUE), 0 },
		{ static_cast<int>(CKey::KT_RED), 0 },
		{ static_cast<int>(CKey::KT_WHITE), 0 },
		{ static_cast<int>(CKey::KT_YELLOW), 0 }
	};
}

CCharacter::~CCharacter() {}

void CCharacter::UpdateCurSprite()
{
	CActor::UpdateCurSprite();
}

void CCharacter::UpdateState(State state, Direction direction)
{
	CActor::UpdateState(state, direction);
}

void CCharacter::Update()
{
	CActor::Update();
}

void CCharacter::DetectCollision(CMap* map, CVector3D position)
{
	if (!map->IsWalkable(position))
	{
		return;
	}

	CMap::MapElem elem_obj = map->GetMap()[CMap::L_OBJ][static_cast<int>(position.y)][static_cast<int>(position.x)];
	CMap::MapElem elem_env_fg = map->GetMap()[CMap::L_ENV_FG][static_cast<int>(position.y)][static_cast<int>(position.x)];
	int move_tile_num = 1;

	if (elem_obj == CMap::ME_OBJ_DOOR_SINGLE_OPEN
		|| elem_obj == CMap::ME_OBJ_DOOR_DOUBLE_LEFT_OPEN
		|| elem_obj == CMap::ME_OBJ_DOOR_DOUBLE_RIGHT_OPEN
		|| elem_env_fg == CMap::ME_ENV_FG_DOOR_WALL_1
		|| elem_env_fg == CMap::ME_ENV_FG_DOOR_WALL_2)
	{
		this->UpdateState(CCharacter::S_MOVE, this->GetDirection());
		move_tile_num++;
		position += CGame::UNIT_VECS[this->GetDirection()];
		while (map->GetMap()[CMap::L_ENV_FG][static_cast<int>(position.y)][static_cast<int>(position.x)] != CMap::ME_EMPTY
			|| map->GetMap()[CMap::L_OBJ][static_cast<int>(position.y)][static_cast<int>(position.x)] != CMap::ME_EMPTY)
		{
			move_tile_num++;
			position += CGame::UNIT_VECS[this->GetDirection()];
			if (position.x < 0 || position.x >= map->GetHeight() || position.y < 0 || position.y >= map->GetWidth())
			{
				break;
			}
		}
		this->SetTargetPositionRender(this->GetPositionRender() + CGame::UNIT_VECS[this->GetDirection()] * CGame::MAP_TILE_SIZE * move_tile_num);
		this->SetTargetPositionLogic(this->GetPositionLogic() + CGame::UNIT_VECS[this->GetDirection()] * move_tile_num);
	}

	else if (elem_obj == CMap::ME_OBJ_DOOR_BLUE_SINGLE_CLOSED
		|| elem_obj == CMap::ME_OBJ_DOOR_BLUE_DOUBLE_LEFT_CLOSED
		|| elem_obj == CMap::ME_OBJ_DOOR_BLUE_DOUBLE_RIGHT_CLOSED
		|| elem_obj == CMap::ME_OBJ_DOOR_RED_SINGLE_CLOSED
		|| elem_obj == CMap::ME_OBJ_DOOR_RED_DOUBLE_LEFT_CLOSED
		|| elem_obj == CMap::ME_OBJ_DOOR_RED_DOUBLE_RIGHT_CLOSED
		|| elem_obj == CMap::ME_OBJ_DOOR_WHITE_SINGLE_CLOSED
		|| elem_obj == CMap::ME_OBJ_DOOR_WHITE_DOUBLE_LEFT_CLOSED
		|| elem_obj == CMap::ME_OBJ_DOOR_WHITE_DOUBLE_RIGHT_CLOSED
		|| elem_obj == CMap::ME_OBJ_DOOR_YELLOW_SINGLE_CLOSED
		|| elem_obj == CMap::ME_OBJ_DOOR_YELLOW_DOUBLE_LEFT_CLOSED
		|| elem_obj == CMap::ME_OBJ_DOOR_YELLOW_DOUBLE_RIGHT_CLOSED)
	{
		map->OpenDoorRender(position);
	}

	else
	{
		this->UpdateState(CCharacter::S_MOVE, this->GetDirection());
		this->SetTargetPositionRender(this->GetPositionRender() + CGame::UNIT_VECS[this->GetDirection()] * CGame::MAP_TILE_SIZE);
		this->SetTargetPositionLogic(this->GetPositionLogic() + CGame::UNIT_VECS[this->GetDirection()]);
	}
}

void CCharacter::Idle()
{
	CActor::Idle();
}

void CCharacter::MoveRender(CVector3D offset)
{
	if (m_sprites[m_cur_sprite]->GetPlayState() != CSprite::PS_CYCLE)
	{
		m_sprites[m_cur_sprite]->SetPlayState(CSprite::PS_CYCLE);
	}
	m_position_render += offset;
	m_sprites[m_cur_sprite]->SetPosition(m_position_render);
}

void CCharacter::MoveLogic(CVector3D offset)
{
	m_position_logic += offset;
}

void CCharacter::Destroy()
{
	CActor::Destroy();
}

void CCharacter::Draw()
{
	CActor::Draw();
}

GET_SET_FUN_DEFINE(CCharacter::Camp, CCharacter, m_camp, Camp)
GET_SET_FUN_DEFINE(CCharacter::Type, CCharacter, m_type, Type)
GET_SET_FUN_DEFINE(string, CCharacter, m_name, Name)
GET_SET_FUN_DEFINE(int, CCharacter, m_hp, HP)
GET_SET_FUN_DEFINE(int, CCharacter, m_max_hp, MaxHP)
GET_SET_FUN_DEFINE(int, CCharacter, m_mp, MP)
GET_SET_FUN_DEFINE(int, CCharacter, m_max_mp, MaxMP)
GET_SET_FUN_DEFINE(int, CCharacter, m_atk, Atk)
GET_SET_FUN_DEFINE(int, CCharacter, m_def, Def)
GET_SET_FUN_DEFINE(CCharacter::KeysMap, CCharacter, m_keys, Keys)
