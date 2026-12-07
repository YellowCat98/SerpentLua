#include <Geode/Geode.hpp>
#include <Globals.hpp>
#include <StartupOperations.hpp>
#include <ui/ScriptsLayer.hpp>
#include <std/PluginEntry.hpp>
#include <Geode/utils/async.hpp>
#include <arc/prelude.hpp>
#include <asp/fs.hpp>

using namespace geode::prelude;
using namespace SerpentLua;

Result<void, std::vector<std::pair<std::string, std::string>>> createDirs(const asp::fs::Path& where, const std::vector<std::string>& dirs) {
	std::vector<std::pair<std::string, std::string>> errs;
	for (auto& dir : dirs) {
		if (!asp::fs::exists(where / dir)) {
			auto result = utils::file::createDirectoryAll(where / dir);
			if (result.isErr()) errs.push_back({dir, result.unwrapErr()});
		}
	}

	if (errs.empty()) return Ok();

	return Err(errs);
}

std::vector<Mod*> getDependants() {
	std::vector<Mod*> ret;
	for (const auto mod : Loader::get()->getAllMods()) {
		if (mod->depends(Mod::get()->getID())) ret.push_back(mod);
	}

	return ret;
}

$on_mod(Loaded) {
	log::info("SerpentLua loaded!");
	log::info("Running Lua version: {}", LUA_VERSION);

	geode::ButtonSettingPressedEventV3(Mod::get(), "open-scripts-btn").listen([] (auto buttonKey) {
		if (buttonKey == "open-scripts") utils::file::openFolder(Mod::get()->getConfigDir() / "scripts");
		// this if statement isnt needed but hey what if i want to add another button
	}).leak();

	auto configDir = Mod::get()->getConfigDir();
	
	auto res = createDirs(configDir, {"scripts"});
	if (res.isErr()) {
		auto errs = *(res.err());
		for (auto& err : errs) {
			log::error("Creating directory {} failed: {}", err.first, err.second);
		}
		return;
	}

	auto initpluginres = ScriptBuiltin::initPlugin();
	if (initpluginres.isErr()) {
		log::error("{}", initpluginres.err().value());
		return;
	}

	for (const auto mod : getDependants()) {
		SerpentLua::globals::pluginsYetToLoad.push_back(mod->getID());
	}

	log::info("Waiting for plugins to load...");

	async::spawn([]() -> arc::Future<> {
		while (!SerpentLua::globals::pluginsYetToLoad.empty()) {
			co_await arc::sleep(asp::Duration::fromMillis(50));
		}

		geode::queueInMainThread([]() {
			log::info("All plugins loaded! Now loading scripts...");
			
			SerpentLua::StartupOperations::loadScripts();
		});
	});
}