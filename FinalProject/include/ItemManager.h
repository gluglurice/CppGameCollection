#pragma once

#include "Item.h"

class CItemManager : public CSingleton<CItemManager>
{
	friend CSingleton<CItemManager>;

protected:
	static map<CItem::EItemType, unique_ptr<CItem>> m_item_map;

	CItemManager();

public:
	void InitAssets();

	unique_ptr<CItem> Create(const CVector3D& position, CItem::EItemType item_type);
};
