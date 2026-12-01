#include "UI.h"

#include <Sprite.h>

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

	string battle_img_path = xml_ui->Attribute("battle_img_path");
	wstring battle_img_path_w(battle_img_path.begin(), battle_img_path.end());
	CGraphic::GetInstance()->LoadTex(battle_img_path_w.c_str(), m_battle_img);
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

void CUI::DrawBattle(CCharacter* character, CCharacter* enemy)
{
	int sprite_index = static_cast<int>(CActor::S_IDLE) * static_cast<int>(CActor::D_COUNT) + static_cast<int>(CActor::D_DOWN);
	CSprite* character_sprite = character->GetSprites()[sprite_index];
	CSprite* enemy_sprite = enemy->GetSprites()[sprite_index];

	CVector3D new_center(0.0f, 0.0f, 0.0f);
	CVector3D new_position_character(CGame::GRAPH_WIDTH * 0.5, CGame::GRAPH_HEIGHT * 0.42, 0.0f);
	CVector3D new_position_enemy(CGame::GRAPH_WIDTH * 0.18, CGame::GRAPH_HEIGHT * 0.42, 0.0f);
	CVector3D new_rotation(0.0f, 0.0f, 0.0f);
	CVector3D new_scale(2.0f, 2.0f, 0.0f);
	CSprite* character_sprite_copy = new CSprite(character_sprite->GetImg(), character_sprite->GetRowNum(), character_sprite->GetColNum(), new_center, new_position_character, new_rotation, new_scale, CSprite::D_DOWN, character_sprite->GetReadMode(), character_sprite->GetPlayRow(), character_sprite->GetPlayCol(), character_sprite->GetFrameTerminal(), character_sprite->GetCycleTerminal());
	CSprite* enemy_sprite_copy = new CSprite(enemy_sprite->GetImg(), enemy_sprite->GetRowNum(), enemy_sprite->GetColNum(), new_center, new_position_enemy, new_rotation, new_scale, CSprite::D_DOWN, enemy_sprite->GetReadMode(), enemy_sprite->GetPlayRow(), enemy_sprite->GetPlayCol(), enemy_sprite->GetFrameTerminal(), enemy_sprite->GetCycleTerminal());

	CGraphic::GetInstance()->DrawTex(m_battle_img, CVector3D(CGame::GRAPH_WIDTH * 0.08, CGame::GRAPH_HEIGHT * 0.3, 0.0f), CVector3D(0, 0, 0), CVector3D(0, 0, 0), CVector3D(CGame::SCALE, CGame::SCALE, 1.0f));
	character_sprite_copy->Draw();
	enemy_sprite_copy->Draw();

	CGraphic::GetInstance()->SetFont(24, 0, L"Bradley Hand ITC");

	wstring str_character_hp = to_wstring(character->GetHP());
	CGraphic::GetInstance()->DrawTextW(str_character_hp, { static_cast<int>(CGame::GRAPH_WIDTH * 0.51), static_cast<int>(CGame::GRAPH_HEIGHT * 0.59), static_cast<int>(CGame::GRAPH_WIDTH * 0.51 + 100), static_cast<int>(CGame::GRAPH_HEIGHT * 0.59 + 20) }, DT_LEFT | DT_TOP, D3DCOLOR_RGBA(255, 241, 210, 255));

	wstring str_character_atk = to_wstring(character->GetAtk());
	CGraphic::GetInstance()->DrawTextW(str_character_atk, { static_cast<int>(CGame::GRAPH_WIDTH * 0.51), static_cast<int>(CGame::GRAPH_HEIGHT * 0.59 + 30), static_cast<int>(CGame::GRAPH_WIDTH * 0.51 + 100), static_cast<int>(CGame::GRAPH_HEIGHT * 0.59 + 50) }, DT_LEFT | DT_TOP, D3DCOLOR_RGBA(255, 241, 210, 255));
	
	wstring str_character_def = to_wstring(character->GetDef());
	CGraphic::GetInstance()->DrawTextW(str_character_def, { static_cast<int>(CGame::GRAPH_WIDTH * 0.51), static_cast<int>(CGame::GRAPH_HEIGHT * 0.59 + 60), static_cast<int>(CGame::GRAPH_WIDTH * 0.51 + 100), static_cast<int>(CGame::GRAPH_HEIGHT * 0.59 + 80) }, DT_LEFT | DT_TOP, D3DCOLOR_RGBA(255, 241, 210, 255));
	
	wstring str_enemy_hp = to_wstring(enemy->GetHP());
	CGraphic::GetInstance()->DrawTextW(str_enemy_hp, { static_cast<int>(CGame::GRAPH_WIDTH * 0.22), static_cast<int>(CGame::GRAPH_HEIGHT * 0.59), static_cast<int>(CGame::GRAPH_WIDTH * 0.22 + 100), static_cast<int>(CGame::GRAPH_HEIGHT * 0.59 + 20) }, DT_LEFT | DT_TOP, D3DCOLOR_RGBA(255, 241, 210, 255));
	
	wstring str_enemy_atk = to_wstring(enemy->GetAtk());
	CGraphic::GetInstance()->DrawTextW(str_enemy_atk, { static_cast<int>(CGame::GRAPH_WIDTH * 0.22), static_cast<int>(CGame::GRAPH_HEIGHT * 0.59 + 30), static_cast<int>(CGame::GRAPH_WIDTH * 0.22 + 100), static_cast<int>(CGame::GRAPH_HEIGHT * 0.59 + 50) }, DT_LEFT | DT_TOP, D3DCOLOR_RGBA(255, 241, 210, 255));
	
	wstring str_enemy_def = to_wstring(enemy->GetDef());
	CGraphic::GetInstance()->DrawTextW(str_enemy_def, { static_cast<int>(CGame::GRAPH_WIDTH * 0.22), static_cast<int>(CGame::GRAPH_HEIGHT * 0.59 + 60), static_cast<int>(CGame::GRAPH_WIDTH * 0.22 + 100), static_cast<int>(CGame::GRAPH_HEIGHT * 0.59 + 80) }, DT_LEFT | DT_TOP, D3DCOLOR_RGBA(255, 241, 210, 255));
}
