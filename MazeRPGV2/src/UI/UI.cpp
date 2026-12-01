#include "UI.h"

#include "Game.h"
#include "Character.h"
#include "Key.h"

int CUI::UI_WIDTH;

CUI::CUI()
{
	TiXmlDocument xml_doc;

	if (!xml_doc.LoadFile(CGame::GAME_INI_PATH.c_str()))
	{
		cerr << "打开XML文件失败：" << CGame::GAME_INI_PATH << endl;
		return;
	}
	TiXmlElement* xml_root = xml_doc.RootElement();
	TiXmlElement* xml_ui = xml_root->FirstChildElement("ui");
	xml_ui->QueryIntAttribute("ui_width", &UI_WIDTH);
	string img_path = xml_ui->Attribute("img_path");
	wstring img_path_w(img_path.begin(), img_path.end());
	CGraphic::GetInstance()->LoadTex(img_path_w.c_str(), m_ui_img);
}

CUI::~CUI() {}

void CUI::DrawBackground()
{
	CGraphic::GetInstance()->DrawTex(m_ui_img, CVector3D(CGame::GRAPH_WIDTH - UI_WIDTH, 0.0f, 0.0f), CVector3D(0, 0, 0), CVector3D(0, 0, 0), CVector3D(CGame::SCALE, CGame::SCALE, 1.0f));
}

void CUI::DrawCharacterAttributes(CCharacter* character)
{
	CGraphic::GetInstance()->SetFont(24, 0, L"Bradley Hand ITC");

	wstring str_hp = to_wstring(character->GetHP()) + L"/" + to_wstring(character->GetMaxHP());
	CGraphic::GetInstance()->DrawTextW(str_hp, { CGame::GRAPH_WIDTH - UI_WIDTH + 100, 32, CGame::GRAPH_WIDTH - UI_WIDTH + 200, 52 }, DT_LEFT | DT_TOP, D3DCOLOR_RGBA(255, 241, 210, 255));

	wstring str_mp = to_wstring(character->GetMP()) + L"/" + to_wstring(character->GetMaxMP());
	CGraphic::GetInstance()->DrawTextW(str_mp, { CGame::GRAPH_WIDTH - UI_WIDTH + 100, 60, CGame::GRAPH_WIDTH - UI_WIDTH + 200, 80 }, DT_LEFT | DT_TOP, D3DCOLOR_RGBA(255, 241, 210, 255));

	wstring str_atk = to_wstring(character->GetAtk());
	CGraphic::GetInstance()->DrawTextW(str_atk, { CGame::GRAPH_WIDTH - UI_WIDTH + 100, 88, CGame::GRAPH_WIDTH - UI_WIDTH + 200, 108 }, DT_LEFT | DT_TOP, D3DCOLOR_RGBA(255, 241, 210, 255));

	wstring str_def = to_wstring(character->GetDef());
	CGraphic::GetInstance()->DrawTextW(str_def, { CGame::GRAPH_WIDTH - UI_WIDTH + 100, 116, CGame::GRAPH_WIDTH - UI_WIDTH + 200, 136 }, DT_LEFT | DT_TOP, D3DCOLOR_RGBA(255, 241, 210, 255));

	wstring str_key_yellow = to_wstring(character->GetKeys()[static_cast<int>(CKey::KT_YELLOW)]);
	CGraphic::GetInstance()->DrawTextW(str_key_yellow, { CGame::GRAPH_WIDTH - UI_WIDTH + 60, 192, CGame::GRAPH_WIDTH - UI_WIDTH + 80, 212 }, DT_LEFT | DT_TOP, D3DCOLOR_RGBA(255, 241, 210, 255));

	wstring str_key_white = to_wstring(character->GetKeys()[static_cast<int>(CKey::KT_WHITE)]);
	CGraphic::GetInstance()->DrawTextW(str_key_white, { CGame::GRAPH_WIDTH - UI_WIDTH + 128, 192, CGame::GRAPH_WIDTH - UI_WIDTH + 148, 212 }, DT_LEFT | DT_TOP, D3DCOLOR_RGBA(255, 241, 210, 255));

	wstring str_key_blue = to_wstring(character->GetKeys()[static_cast<int>(CKey::KT_BLUE)]);
	CGraphic::GetInstance()->DrawTextW(str_key_blue, { CGame::GRAPH_WIDTH - UI_WIDTH + 60, 248, CGame::GRAPH_WIDTH - UI_WIDTH + 80, 268 }, DT_LEFT | DT_TOP, D3DCOLOR_RGBA(255, 241, 210, 255));

	wstring str_key_red = to_wstring(character->GetKeys()[static_cast<int>(CKey::KT_RED)]);
	CGraphic::GetInstance()->DrawTextW(str_key_red, { CGame::GRAPH_WIDTH - UI_WIDTH + 128, 248, CGame::GRAPH_WIDTH - UI_WIDTH + 148, 268 }, DT_LEFT | DT_TOP, D3DCOLOR_RGBA(255, 241, 210, 255));
}
