#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <ui/ScriptsLayer.hpp>
#include <ui/SelectLayer.hpp>

using namespace geode::prelude;
using namespace SerpentLua;
using namespace SerpentLua;

class $modify(SerpentLuaMenuLayer, MenuLayer) {
	bool init() {
		if (!MenuLayer::init()) return false;

		auto bottomMenu = static_cast<CCMenu*>(this->getChildByID("bottom-menu"));
		auto btn = CCMenuItemExt::createSpriteExtra(CircleButtonSprite::create(CCSprite::create("serpentluaButton.png"_spr), CircleBaseColor::Green, CircleBaseSize::MediumAlt), [](CCObject*) {
			CCDirector::get()->pushScene(CCTransitionFade::create(0.5f, ui::SelectLayer::scene()));
		});
		btn->setID("serpentlua-btn"_spr);
		bottomMenu->addChild(btn);

		bottomMenu->updateLayout();

		return true;
	}
};