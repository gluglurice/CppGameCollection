#pragma once

#include <Graphic.h>
#include <soloud.h>
#include <soloud_wav.h>
#include <soloud_thread.h>

class CSFXManager : public CSingleton<CSFXManager>
{
	friend class CSingleton<CSFXManager>;

public:
	enum ESFXType
	{
		SFXT_BGM_MENU,
		SFXT_BGM_GAME,
		SFXT_BGM_FEVER,
		SFXT_SHOOT,
		SFXT_HIT,
		SFXT_EXPLODE,
		SFXT_COLLECT_POWER,
		SFXT_COUNT,
	};

	struct SFX
	{
		ESFXType type;
		SoLoud::Wav sample;
		unsigned handle;
		float volume;
	};

protected:
	SoLoud::Soloud m_soloud;
	vector<SFX> m_sfxs;
	bool m_initialized = false;

	CSFXManager();

public:
	void InitAssets();

	void Play(ESFXType type, bool is_loop, float volume = -1.0f, bool is_continuous = false);
	void StopAll();

	void Destroy();
};
