#include <Geode/Geode.hpp>
#include <Geode/modify/RingObject.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

class $modify(RingObject) {
	void spawnCircle() {
		if (!Mod::get()->getSettingValue<bool>("disable-orb-ring")) {
			RingObject::spawnCircle();
		}
	}
};

class $modify(PlayerObject) {
    void ringJump(RingObject* object, bool skipCheck) {
        if (Mod::get()->getSettingValue<bool>("disable-orb-click-effects") && object) {
            bool original = object->m_hasNoEffects;
            object->m_hasNoEffects = true;
            PlayerObject::ringJump(object, skipCheck);
            object->m_hasNoEffects = original;
        } else {
            PlayerObject::ringJump(object, skipCheck);
        }
    }
};