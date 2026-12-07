#include <RuntimeManager.hpp>
#include <Utility.hpp>
#include <Plugin.hpp>

using namespace geode::prelude;
using namespace SerpentLua;

std::function<void(Plugin*, lua_State*)> Plugin::getEntry() {
	return entry;
}

std::string Plugin::getName() {
	return name;
}

std::string Plugin::getID() {
	return id;
}

std::string Plugin::getVersion() {
	return version;
}

Mod* Plugin::getMod() {
	return mod;
}

int Plugin::getLoadCount() {
	return loadCount;
}

void Plugin::setPlugin() {
	return RuntimeManager::get()->setPlugin(this);
}

Plugin* Plugin::create(std::unordered_map<std::string, std::string> metadata, Mod* mod, std::function<void(Plugin*, lua_State*)> entry) {
	if (!(metadata.contains("name") && metadata.contains("id") && metadata.contains("version"))) return nullptr;
	log::info("Plugin {}: initialized by mod {}", metadata.at("id"), mod->getID());
	auto ret = new Plugin();
	ret->loadCount = 0;

	ret->name = metadata.at("name");
	ret->id = metadata.at("id");
	ret->version = metadata.at("version");
	ret->mod = mod;
	ret->entry = std::move(entry);

	return ret;
}