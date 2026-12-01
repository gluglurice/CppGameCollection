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

	/* 检测与 物品 Key 的碰撞 */
	if (elem_obj == CMap::ME_OBJ_ITEM_KEY_BLUE
		|| elem_obj == CMap::ME_OBJ_ITEM_KEY_RED
		|| elem_obj == CMap::ME_OBJ_ITEM_KEY_WHITE
		|| elem_obj == CMap::ME_OBJ_ITEM_KEY_YELLOW)
	{
		CKey* key = dynamic_cast<CKey*>(map->GetObjects()[position]);
		AcquireKey(static_cast<int>(key->GetKeyType()));
		map->RemoveObj(position);
		this->UpdateState(CCharacter::S_MOVE, this->GetDirection());
		this->SetTargetPositionRender(this->GetPositionRender() + CGame::UNIT_VECS[this->GetDirection()] * CGame::MAP_TILE_SIZE);
		this->SetTargetPositionLogic(this->GetPositionLogic() + CGame::UNIT_VECS[this->GetDirection()]);
		return;
	}

	/* 检测与 物品 Potion 和 Equipment 的碰撞 */
	if (elem_obj == CMap::ME_OBJ_ITEM_POTION_HEAL
		|| elem_obj == CMap::ME_OBJ_ITEM_POTION_MANA
		|| elem_obj == CMap::ME_OBJ_ITEM_POTION_BUFF_ATK
		|| elem_obj == CMap::ME_OBJ_ITEM_POTION_BUFF_DEF
		|| elem_obj == CMap::ME_OBJ_ITEM_EQUIP_SWORD
		|| elem_obj == CMap::ME_OBJ_ITEM_EQUIP_SHIELD)
	{
		CItem* item = dynamic_cast<CItem*>(map->GetObjects()[position]);
		UseItem(item);
		map->RemoveObj(position);
		this->UpdateState(CCharacter::S_MOVE, this->GetDirection());
		this->SetTargetPositionRender(this->GetPositionRender() + CGame::UNIT_VECS[this->GetDirection()] * CGame::MAP_TILE_SIZE);
		this->SetTargetPositionLogic(this->GetPositionLogic() + CGame::UNIT_VECS[this->GetDirection()]);
		return;
	}

	/* 检测与 敌人 的碰撞 */
	if (elem_obj == CMap::ME_OBJ_MONSTER_SKELETON_1
		|| elem_obj == CMap::ME_OBJ_MONSTER_SKELETON_2
		|| elem_obj == CMap::ME_OBJ_MONSTER_SKELETON_3
		|| elem_obj == CMap::ME_OBJ_MONSTER_SKELETON_4)
	{
		CCharacter* enemy = dynamic_cast<CCharacter*>(map->GetObjects()[position]);
		EnterBattle(enemy);
		return;
	}

	/* 检测与 开门 的碰撞 */
	if (elem_obj == CMap::ME_OBJ_DOOR_SINGLE_OPEN
		|| elem_obj == CMap::ME_OBJ_DOOR_DOUBLE_LEFT_OPEN
		|| elem_obj == CMap::ME_OBJ_DOOR_DOUBLE_RIGHT_OPEN
		|| elem_obj == CMap::ME_OBJ_DOOR_WHITE_SINGLE_OPEN
		|| elem_obj == CMap::ME_OBJ_DOOR_WHITE_DOUBLE_LEFT_OPEN
		|| elem_obj == CMap::ME_OBJ_DOOR_WHITE_DOUBLE_RIGHT_OPEN
		|| elem_env_fg == CMap::ME_ENV_FG_DOOR_WALL_1
		|| elem_env_fg == CMap::ME_ENV_FG_DOOR_WALL_EXIT_1)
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

		if (elem_obj == CMap::ME_OBJ_DOOR_WHITE_SINGLE_OPEN
			|| elem_obj == CMap::ME_OBJ_DOOR_WHITE_DOUBLE_LEFT_OPEN
			|| elem_obj == CMap::ME_OBJ_DOOR_WHITE_DOUBLE_RIGHT_OPEN)
		{
			CGame::GetInstance()->ChangeLevel(1);
		}
		else if (elem_env_fg == CMap::ME_ENV_FG_DOOR_WALL_EXIT_1)
		{
			CGame::GetInstance()->ChangeLevel(-1);
		}

		return;
	}

	/* 检测与 闭门 的碰撞 */
	if (elem_obj == CMap::ME_OBJ_DOOR_BLUE_SINGLE_CLOSED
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
		int key_type = -1;
		switch (elem_obj)
		{
		case CMap::ME_OBJ_DOOR_BLUE_SINGLE_CLOSED:
		case CMap::ME_OBJ_DOOR_BLUE_DOUBLE_LEFT_CLOSED:
		case CMap::ME_OBJ_DOOR_BLUE_DOUBLE_RIGHT_CLOSED:
			key_type = static_cast<int>(CKey::KT_BLUE);
			break;
		case CMap::ME_OBJ_DOOR_RED_SINGLE_CLOSED:
		case CMap::ME_OBJ_DOOR_RED_DOUBLE_LEFT_CLOSED:
		case CMap::ME_OBJ_DOOR_RED_DOUBLE_RIGHT_CLOSED:
			key_type = static_cast<int>(CKey::KT_RED);
			break;
		case CMap::ME_OBJ_DOOR_WHITE_SINGLE_CLOSED:
		case CMap::ME_OBJ_DOOR_WHITE_DOUBLE_LEFT_CLOSED:
		case CMap::ME_OBJ_DOOR_WHITE_DOUBLE_RIGHT_CLOSED:
			key_type = static_cast<int>(CKey::KT_WHITE);
			break;
		case CMap::ME_OBJ_DOOR_YELLOW_SINGLE_CLOSED:
		case CMap::ME_OBJ_DOOR_YELLOW_DOUBLE_LEFT_CLOSED:
		case CMap::ME_OBJ_DOOR_YELLOW_DOUBLE_RIGHT_CLOSED:
			key_type = static_cast<int>(CKey::KT_YELLOW);
			break;
		}

		if (key_type != -1 && m_keys[key_type] > 0)
		{
			UseKey(key_type);
			map->OpenDoorRender(position);
		}
		return;
	}

	/* 无碰撞 */
	this->UpdateState(CCharacter::S_MOVE, this->GetDirection());
	this->SetTargetPositionRender(this->GetPositionRender() + CGame::UNIT_VECS[this->GetDirection()] * CGame::MAP_TILE_SIZE);
	this->SetTargetPositionLogic(this->GetPositionLogic() + CGame::UNIT_VECS[this->GetDirection()]);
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

void CCharacter::AcquireKey(int key_type)
{
	m_keys[key_type]++;
}

void CCharacter::UseKey(int key_type)
{
	if (m_keys[key_type] > 0)
	{
		m_keys[key_type]--;
	}
}

void CCharacter::UseItem(CItem* item)
{
	m_hp = min(m_hp + item->GetHP(), m_max_hp);
	m_mp = min(m_mp + item->GetMP(), m_max_mp);
	m_atk += item->GetAtk();
	m_def += item->GetDef();
}

void CCharacter::EnterBattle(CCharacter* enemy)
{
	this->SetState(CActor::S_BATTLE);
	enemy->SetState(CActor::S_BATTLE);
}

void CCharacter::Attack(CCharacter* other)
{
	int damage = max(this->GetAtk() - other->GetDef(), 0);
	if (other->GetHP() > damage)
	{
		other->SetHP(other->GetHP() - damage);
	}
	else
	{
		other->SetHP(0);
		other->SetState(CActor::S_DEAD);
		this->SetState(CActor::S_IDLE);
	}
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
