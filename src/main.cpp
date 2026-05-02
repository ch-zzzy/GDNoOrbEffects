#include <Geode/Geode.hpp>
#include <Geode/modify/RingObject.hpp>

using namespace geode::prelude;

class $modify(RingObject) {
	void spawnCircle() {
		if (!Mod::get()->getSettingValue<bool>("disable-orb-ring")) {
			RingObject::spawnCircle();
		}
	}
};

$execute {
	auto dashBoomPatchResult = 
	Mod::get()->patch(reinterpret_cast<void*>(base::get() + 0x395e5f),
	{ 0x90, 0xe9, 0x14, 0x02, 0x00, 0x00 });

	if (dashBoomPatchResult.isErr()) {
		log::error("Failed to patch PlayerObject::startDashing");
		return;
	}

	auto dashBoomPatch = dashBoomPatchResult.unwrap();

	if (!Mod::get()->getSettingValue<bool>("disable-dash-boom")) {
		static_cast<void>(dashBoomPatch->disable());
	}

	listenForSettingChanges<bool>("disable-dash-boom", [dashBoomPatch](bool value) {
		if (value) {
			static_cast<void>(dashBoomPatch->enable());
		} else {
			static_cast<void>(dashBoomPatch->disable());
		}
	});
}