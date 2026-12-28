#include <Geode/Geode.hpp>
#include <cmath>

using namespace geode::prelude;

#include <Geode/modify/FMODAudioEngine.hpp>
class $modify(FixedAudioEngine, FMODAudioEngine) {
	virtual void update(float dt) {
		float backgroundMusicVolume = this->m_musicVolume;
		this->m_backgroundMusicChannel->setVolume(calculateFixedVolume(backgroundMusicVolume));

		float sfxVolume = this->m_sfxVolume;
		float fixedSfxVolume = calculateFixedVolume(sfxVolume);
		this->m_globalChannel->setVolume(fixedSfxVolume);
		this->m_reverbChannel->setVolume(fixedSfxVolume);
	}

	float calculateFixedVolume(float volume) {
		// Special case completely silent
		if (volume == 0) {
			return 0;
		}

		return clampf(pow(volume, 2.5), 0.004, 1);
	}
};
