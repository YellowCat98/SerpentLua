#include <Geode/modify/CCLayer.hpp>
#include <Geode/Geode.hpp>
#include <std/UI.hpp>

using namespace geode::prelude;
using namespace SerpentLua;

class $modify(CCLayer) {
    bool init() {
        if (!CCLayer::init()) return false;

        queueInMainThread([this]() {
            for (const auto& [k, v] : ScriptBuiltin::ui::hooks) {
                for (const auto& [idObj, funcObj] : v) {
                    auto id = idObj.as<std::string>();
                    sol::function func = funcObj.as<sol::function>();

                    if (this->getID() == id) {
                        func(ScriptBuiltin::ui::Node::createFromCCNode(k, sol::make_object(k, this), ScriptBuiltin::Enums::ui::NodeType::Node));
                    }
                }
            }
        });

        return true;
    }
};