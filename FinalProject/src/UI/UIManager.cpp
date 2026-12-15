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

	TiXmlElement* xml_game_over = xml_ui->FirstChildElement("GameOver");
	img_path = xml_game_over->Attribute("img_path");
	img_path_w = wstring(img_path.begin(), img_path.end());
	CGraphic::GetInstance()->LoadTex(img_path_w.c_str(), m_game_over_img);
}

void CUIManager::DrawScore(int score)
{
	CGraphic::GetInstance()->SetFont(32, 0, L"Bradley Hand ITC");
	CGraphic::GetInstance()->DrawTextW(L"分数", {10, 10, 110, 40}, DT_LEFT | DT_TOP, D3DCOLOR_RGBA(255, 241, 210, 255));
	CGraphic::GetInstance()->DrawTextW(to_wstring(score), { 12, 40, 110, 70 }, DT_LEFT | DT_TOP, D3DCOLOR_RGBA(255, 241, 210, 255));
}

void CUIManager::DrawGameOver()
{
	CGraphic::GetInstance()->DrawTex(m_game_over_img, CVector3D(0.0f, 0.0f, 0.0f), CVector3D(0.0f, 0.0f, 0.0f), CVector3D(0.0f, 0.0f, 0.0f), CVector3D(CGame::SCALE, CGame::SCALE, 1.0f));

	CGraphic::GetInstance()->SetFont(32, 0, L"Bradley Hand ITC");
	CGraphic::GetInstance()->DrawTextW(to_wstring(m_best_score), { 200, 330, 290, 360 }, DT_CENTER | DT_CENTER, D3DCOLOR_RGBA(145, 93, 39, 255));
}

GET_SET_FUN_DEFINE(int, CUIManager, m_best_score, BestScore);
