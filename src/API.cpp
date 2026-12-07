#define GEODE_DEFINE_EVENT_EXPORTS
#include <api/SerpentLua.hpp>
#include <Plugin.hpp>
#include <RuntimeManager.hpp>
#include <Globals.hpp>

using namespace SerpentLua;

void api::Plugin::create(std::unordered_map<std::string, std::string> metadata, geode::Mod *mod, std::function<void (lua_State *)> entry) {
    if (!(metadata.contains("name") && metadata.contains("id") && metadata.contains("version"))) return;

    auto plugin = SerpentLua::Plugin::create(metadata, mod, std::move(entry));
    plugin->setPlugin();
}

std::string api::Plugin::getName(const std::string& id) {
    if (auto plugin = RuntimeManager::get()->getPluginByID(id)) {
        return plugin->getName();
    }
    return "";
}

std::string api::Plugin::getVersion(const std::string& id) {
    if (auto plugin = RuntimeManager::get()->getPluginByID(id)) {
        return plugin->getVersion();
    }
    return "";
}

int api::Plugin::getLoadCount(const std::string& id) {
    if (auto plugin = RuntimeManager::get()->getPluginByID(id)) {
        return plugin->getLoadCount();
    }
    return -1;
}

void api::Plugin::needsToInit(geode::Mod* mod) {
    SerpentLua::globals::pluginsYetToLoad.push_back(mod);
}

void api::Plugin::initDone(geode::Mod* mod) {
    std::erase(SerpentLua::globals::pluginsYetToLoad, mod);
}

lua_State* api::Script::getLuaState(const std::string& id) {
    for (const auto& script : RuntimeManager::get()->getAllLoadedScripts()) {
        if (script.second->getMetadata()->getID() == id) return script.second->getLuaState();
    }
    return nullptr;
}

std::string api::Script::getID(lua_State* state) {
    for (const auto& script : RuntimeManager::get()->getAllLoadedScripts()) {
        if (script.second->getLuaState() == state) return script.second->getMetadata()->getID();
    }
    return "";
}

std::string api::Script::getName(const std::string& id) {
    if (auto script = RuntimeManager::get()->getScriptByID(id)) {
        return script->getName();
    }

    return "";
}

std::string api::Script::getDeveloper(const std::string& id) {
    if (auto script = RuntimeManager::get()->getScriptByID(id)) {
        return script->getDeveloper();
    }

    return "";
}

std::string api::Script::getVersion(const std::string& id) {
    if (auto script = RuntimeManager::get()->getScriptByID(id)) {
        return script->getVersion();
    }

    return "";
}

std::string api::Script::getSerpentVersion(const std::string& id) {
    if (auto script = RuntimeManager::get()->getScriptByID(id)) {
        return script->getSerpentVersion();
    }

    return "";
}

std::string api::Script::getPath(const std::string& id) {
    if (auto script = RuntimeManager::get()->getScriptByID(id)) {
        return script->getPath();
    }

    return "";
}