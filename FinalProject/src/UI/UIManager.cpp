#include "UIManager.h"

#include "Game.h"

CUIManager::CUIManager()
{
	TiXmlDocument xml_doc;

	if (!xml_doc.LoadFile(GAME_INI_PATH))
	{
		cerr << "打开XML文件失败：" << GAME_INI_PATH << endl;
		return;
	}
	TiXmlElement* xml_root = xml_doc.RootElement();
	TiXmlElement* xml_ui = xml_root->FirstChildElement("UI");

	xml_ui->QueryIntAttribute("best_score", &m_best_score);

	for (TiXmlElement* xml_image = xml_ui->FirstChildElement("Image"); xml_image; xml_image = xml_image->NextSiblingElement("Image"))
	{
		EUIType type;
		xml_image->QueryIntAttribute("type", reinterpret_cast<int*>(&type));
		string img_path = xml_image->Attribute("img_path");
		wstring img_path_w = wstring(img_path.begin(), img_path.end());
		CGraphic::GetInstance()->LoadTex(img_path_w.c_str(), m_ui_images[type]);
	}
}

void CUIManager::DrawMenu()
{
	CGraphic::GetInstance()->DrawTex(m_ui_images[UIT_MENU], CVector3D(0.0f, 0.0f, 0.0f), CVector3D(0.0f, 0.0f, 0.0f), CVector3D(0.0f, 0.0f, 0.0f), CVector3D(CGame::SCALE, CGame::SCALE, 1.0f));
}

void CUIManager::DrawGameOver()
{
	CGraphic::GetInstance()->DrawTex(m_ui_images[UIT_GAME_OVER], CVector3D(0.0f, 0.0f, 0.0f), CVector3D(0.0f, 0.0f, 0.0f), CVector3D(0.0f, 0.0f, 0.0f), CVector3D(CGame::SCALE, CGame::SCALE, 1.0f));

	CGraphic::GetInstance()->SetFont(32, 0, L"Bradley Hand ITC");
	CGraphic::GetInstance()->DrawTextW(to_wstring(m_best_score), { 200, 330, 290, 360 }, DT_CENTER | DT_CENTER, D3DCOLOR_RGBA(145, 93, 39, 255));
}

void CUIManager::DrawScore(int score)
{
	CGraphic::GetInstance()->SetFont(32, 0, L"Bradley Hand ITC");
	CGraphic::GetInstance()->DrawTextW(L"分数", { 10, 10, 110, 40 }, DT_LEFT | DT_TOP, D3DCOLOR_RGBA(255, 241, 210, 255));
	CGraphic::GetInstance()->DrawTextW(to_wstring(score), { 12, 40, 110, 70 }, DT_LEFT | DT_TOP, D3DCOLOR_RGBA(255, 241, 210, 255));
}

void CUIManager::DrawPower(int power_level)
{
	EUIType ui_type = static_cast<EUIType>(UIT_POWER_0 + power_level);
	CGraphic::GetInstance()->DrawTex(m_ui_images[ui_type], CVector3D(0.0f, 0.0f, 0.0f), CVector3D(0.0f, 0.0f, 0.0f), CVector3D(0.0f, 0.0f, 0.0f), CVector3D(CGame::SCALE, CGame::SCALE, 1.0f));
}

GET_SET_FUN_DEFINE(int, CUIManager, m_best_score, BestScore);
