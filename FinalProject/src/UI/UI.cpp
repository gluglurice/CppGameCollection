#include "UI.h"

#include <Sprite.h>

#include "Game.h"
#include "Ship.h"

CUI::CUI()
{
	TiXmlDocument xml_doc;

	if (!xml_doc.LoadFile(GAME_INI_PATH))
	{
		cerr << "打开XML文件失败：" << GAME_INI_PATH << endl;
		return;
	}
	TiXmlElement* xml_root = xml_doc.RootElement();
	TiXmlElement* xml_ui = xml_root->FirstChildElement("ui");
}

CUI::~CUI() {}

void CUI::DrawShipAttributes(CShip* ship)
{

}
