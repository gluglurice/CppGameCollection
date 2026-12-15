#pragma once

#include "Map.h"

class CMapManager : public CSingleton<CMapManager>
{
	friend CSingleton<CMapManager>;

protected:
	static vector<unique_ptr<CMap>> m_maps;
	static vector<vector<vector<int>>> m_obstacles;

	bool m_should_generate_obstacles;
	int m_obstacle_width;
	int m_obstacle_height;

	/* 障碍物对象池 */
	/* 对象池 vector 排列规则：Ship * ST_COUNT、Item * IT_COUNT */
	vector<int> m_pool_sizes;
	vector<vector<unique_ptr<CActor>>> m_pools;
	vector<list<CActor*>> m_active;
	vector<list<CActor*>> m_inactive;

	CMapManager();

	void Expand(int new_pool_size, int type_index);
	void ExpandAll(int new_pool_size);

	bool CheckOutOfBoundary(CActor* actor);
	void DetectAndHandleCollision(CActor* actor, CActor* other);

public:
	void InitAssets();
	void InitPool();
	void ClearActive();

	vector<unique_ptr<CMap>> GetConcatMap(int level);
	void CreateObstacles(float velocity = -1.0f);

	void StartFever();
	void EndFever();

	void Update();
	void DrawObstacles();

	bool GetShouldGenerateObstacles();
	vector<list<CActor*>> GetActiveObstacles();
};
