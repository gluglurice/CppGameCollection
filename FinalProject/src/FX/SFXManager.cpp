#include "SFXManager.h"

#include "Game.h"

CSFXManager::CSFXManager()
{
	InitAssets();
}

void CSFXManager::InitAssets()
{
	TiXmlDocument xml_doc;

	if (!xml_doc.LoadFile(GAME_INI_PATH))
	{
		cerr << "打开XML文件失败：" << GAME_INI_PATH << endl;
		return;
	}
	TiXmlElement* xml_root = xml_doc.RootElement();
	TiXmlElement* xml_fx = xml_root->FirstChildElement("FX");

	SoLoud::result result = m_soloud.init();
	if (result != SoLoud::SO_NO_ERROR)
	{
		cerr << "SoLoud 初始化失败：" << result << " (" << m_soloud.getErrorString(result) << ")" << endl;
		return;
	}
	m_initialized = true;
	m_sfxs = vector<SFX>(SFXT_COUNT);

	for (TiXmlElement* xml_sfx = xml_fx->FirstChildElement("SFX"); xml_sfx; xml_sfx = xml_sfx->NextSiblingElement("SFX"))
	{
		float volume;
		ESFXType type;

		xml_sfx->QueryFloatAttribute("volume", &volume);
		xml_sfx->QueryIntAttribute("type", reinterpret_cast<int*>(&type));
		string src_path = xml_sfx->Attribute("src_path");

		m_sfxs[type].type = type;
		m_sfxs[type].volume = volume;
		SoLoud::result result = m_sfxs[type].sample.load(src_path.c_str());
		if (result != SoLoud::SO_NO_ERROR)
		{
			cerr << "音频加载失败：" << src_path << " (" << result << ")" << endl;
		}
	}
}

void CSFXManager::Play(ESFXType type, bool is_loop, float volume, bool is_continuous)
{
	if (!m_initialized || type < 0 || type >= SFXT_COUNT)
	{
		return;
	}

	if (!is_continuous || !m_soloud.isValidVoiceHandle(m_sfxs[type].handle))
	{
		m_sfxs[type].handle = m_soloud.play(m_sfxs[type].sample);
	}
	m_soloud.setLooping(m_sfxs[type].handle, is_loop);
	if (volume < 0.0f)
	{
		volume = m_sfxs[type].volume;
	}
	m_soloud.setVolume(m_sfxs[type].handle, volume);
}

void CSFXManager::StopAll()
{
	m_soloud.stopAll();
}

void CSFXManager::Destroy()
{
	if (m_initialized)
	{
		m_soloud.deinit();
		m_initialized = false;
	}
}
