#pragma once

#include <Singleton.h>
#include <Graphic.h>

class CCharacter;

class CUI : public CSingleton<CUI>
{
	friend class CSingleton<CUI>;

protected:
	static int UI_WIDTH;

	Image m_ui_img;

	CUI();

public:
	~CUI();

	void DrawBackground();

	void DrawCharacterAttributes(CCharacter* character);
};
