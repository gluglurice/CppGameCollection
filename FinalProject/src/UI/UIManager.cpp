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

	string img_path;
	wstring img_path_w;

	TiXmlElement* xml_score = xml_ui->FirstChildElement("Score");
	img_path = xml_score->Attribute("img_path");
	img_path_w = wstring(img_path.begin(), img_path.end());
	CGraphic::GetInstance()->LoadTex(img_path_w.c_str(), m_score_img);

	TiXmlElement* xml_best = xml_ui->FirstChildElement("Best");
	img_path = xml_best->Attribute("img_path");
	img_path_w = wstring(img_path.begin(), img_path.end());
	CGraphic::GetInstance()->LoadTex(img_path_w.c_str(), m_best_img);
	xml_best->QueryIntAttribute("score", &m_best_score);
}

void CUIManager::DrawScore(int score)
{
	CGraphic::GetInstance()->SetFont(24, 0, L"Bradley Hand ITC");
	CGraphic::GetInstance()->DrawTextW(L"分数", {10, 10, 110, 30}, DT_LEFT | DT_TOP, D3DCOLOR_RGBA(255, 241, 210, 255));
	CGraphic::GetInstance()->DrawTextW(to_wstring(score), { 12, 30, 110, 50 }, DT_LEFT | DT_TOP, D3DCOLOR_RGBA(255, 241, 210, 255));
}
