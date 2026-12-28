#include <Geode/Geode.hpp>
#include <Geode/binding_arm/FLAlertLayer.hpp>
#include <Geode/binding_arm/FMODAudioEngine.hpp>
#include <cmath>

using namespace geode::prelude;

#include <Geode/modify/FMODAudioEngine.hpp>
class $modify(FixedAudioEngine, FMODAudioEngine) {
	void setBackgroundMusicVolume(float volume) {
		FMODAudioEngine::setBackgroundMusicVolume(calculateFixedVolume(volume));
	}

	void setEffectsVolume(float volume) {
		FMODAudioEngine::setEffectsVolume(calculateFixedVolume(volume));
	}

	float calculateFixedVolume(float volume) {
		// Special case completely silent
		if (volume == 0) {
			return 0;
		}

		return clampf(pow(volume, 2.5), 0.004, 1);
	}
};
