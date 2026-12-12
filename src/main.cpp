#include <Geode/Geode.hpp>

#ifdef GEODE_IS_IOS
	#include <objc/message.h>
	#include <objc/runtime.h>
#endif

using namespace geode::prelude;

// Draw Divide (iOS) - port of "Draw divide" by zmx and mat
// https://github.com/matcool/geode-mods/tree/main/draw-divide
// Only get_refresh_rate() differs from the original (Windows) version.

double get_refresh_rate() {
	static const double refresh_rate = [] {
#ifdef GEODE_IS_IOS
		// Equivalent of: [[UIScreen mainScreen] maximumFramesPerSecond]
		// done through the objc runtime so no .mm file / UIKit link is needed
		// (UIKit is already loaded in the game process).
		// This returns 60 on regular screens and 120 on ProMotion screens.
		if (Class screenClass = objc_getClass("UIScreen")) {
			auto mainScreen = reinterpret_cast<id (*)(Class, SEL)>(objc_msgSend)(
				screenClass, sel_registerName("mainScreen")
			);
			if (mainScreen) {
				auto fps = reinterpret_cast<long (*)(id, SEL)>(objc_msgSend)(
					mainScreen, sel_registerName("maximumFramesPerSecond")
				);
				if (fps > 0) {
					return static_cast<double>(fps);
				}
			}
		}
#endif
		return 60.0;
	}();
	return refresh_rate;
}

double g_delta_count = 0.0;
bool g_enabled = true;
bool g_force_target_fps = false;
int g_force_fps = 60;

// #define DEBUG_FPS

#ifdef DEBUG_FPS
int count_total = 0;
int count_render = 0;
double total_time = 0.0;
#endif

#include <Geode/modify/CCDirector.hpp>
class $modify(CCDirector) {
	void drawScene() {
		// disable for first 150 frames of game being open
		if (!g_enabled || this->getTotalFrames() < 150) {
			return CCDirector::drawScene();
		}

		const double target_fps = g_force_target_fps ? static_cast<double>(g_force_fps) : get_refresh_rate();

		const double target_delta = 1.0 / target_fps;

		g_delta_count += this->getActualDeltaTime();

#ifdef DEBUG_FPS
		++count_total;
		total_time += this->getActualDeltaTime();
#endif

		// run full scene draw (glClear, visit) each time the counter is full
		if (g_delta_count >= target_delta) {
			// keep left over
			g_delta_count -= target_delta;
#ifdef DEBUG_FPS
			++count_render;
#endif
			return CCDirector::drawScene();
		}

#ifdef DEBUG_FPS
		if (total_time >= 1.f) {
			total_time = 0.0;
			log::debug("{} fps, {} tps", count_render, count_total);
			count_render = 0;
			count_total = 0;
		}
#endif

		// otherwise, we only run updates

		if (!this->isPaused()) {
			this->CCDirector::getScheduler()->CCScheduler::update(this->CCDirector::getDeltaTime());
		}

		if (this->getNextScene()) {
			this->setNextScene();
		}
	}
};

$on_mod(Loaded) {
	listenForSettingChanges<bool>("enabled", [](bool value) {
		g_enabled = value;
	});
	listenForSettingChanges<bool>("override-visual-fps", [](bool value) {
		g_force_target_fps = value;
	});
	listenForSettingChanges<int>("visual-fps", [](int value) {
		g_force_fps = value;
	});
	g_enabled = Mod::get()->getSettingValue<bool>("enabled");
	g_force_target_fps = Mod::get()->getSettingValue<bool>("override-visual-fps");
	g_force_fps = Mod::get()->getSettingValue<int>("visual-fps");
}
