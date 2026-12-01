#pragma once

#include "Actor.h"

class CItem;

class CCharacter : public CActor
{
public:
	enum Camp
	{
		C_PLAYER,
		C_ENEMY,
		C_COUNT,
	};

	enum Type
	{
		T_LINK,
		T_SKELETON_1,
		T_SKELETON_2,
		T_SKELETON_3,
		T_SKELETON_4,
		T_COUNT,
	};

	using KeysMap = map<int, int>;

GET_SET_FUN_DECLAR(Camp, m_camp, Camp)
GET_SET_FUN_DECLAR(Type, m_type, Type)
GET_SET_FUN_DECLAR(string, m_name, Name)
GET_SET_FUN_DECLAR(int, m_hp, HP)
GET_SET_FUN_DECLAR(int, m_max_hp, MaxHP)
GET_SET_FUN_DECLAR(int, m_mp, MP)
GET_SET_FUN_DECLAR(int, m_max_mp, MaxMP)
GET_SET_FUN_DECLAR(int, m_atk, Atk)
GET_SET_FUN_DECLAR(int, m_def, Def)
GET_SET_FUN_DECLAR(KeysMap, m_keys, Keys)

public:
	CCharacter();
	CCharacter(CVector3D center, CVector3D position_logic, CVector3D position_render, CVector3D rotation, CVector3D scale, int tile_size, Direction direction, float velocity, State state, CActor::SpritesMap sprites, Camp camp, Type type, string name, int max_hp, int max_mp, int atk, int def);
	~CCharacter();

	void UpdateCurSprite() override;
	void UpdateState(State state, Direction direction) override;
	void Update() override;

	void DetectCollision(CMap* map, CVector3D position) override;
	void Idle() override;
	void MoveRender(CVector3D offset);
	void MoveLogic(CVector3D offset);
	void AcquireKey(int key_type);
	void UseKey(int key_type);
	void UseItem(CItem* item);
	void EnterBattle(CCharacter* enemy);
	void Attack(CCharacter* other);

	void Destroy() override;
	void Draw() override;
};
