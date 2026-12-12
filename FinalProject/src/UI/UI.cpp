#include "UI.h"

#include "Game.h"

CUI::CUI()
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
}

void CUI::DrawScore(int score, int best)
{
	CGraphic::GetInstance()->DrawTex(m_best_img, CVector3D(0.0f, 0.0f, 0.0f), CVector3D(0.0f, 0.0f, 0.0f), CVector3D(0.0f, 0.0f, 0.0f), CVector3D(CGame::SCALE, CGame::SCALE, 1.0f));
	CGraphic::GetInstance()->DrawTex(m_score_img, CVector3D(0.0f, m_best_img.height * CGame::SCALE, 0.0f), CVector3D(0.0f, 0.0f, 0.0f), CVector3D(0.0f, 0.0f, 0.0f), CVector3D(CGame::SCALE, CGame::SCALE, 1.0f));
}
