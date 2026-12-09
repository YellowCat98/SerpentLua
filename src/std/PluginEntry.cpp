#include "Geode/utils/file.hpp"
#include <std/PluginEntry.hpp>
#include <std/Playground.hpp>
#include <std/UI.hpp>
#include <std/Enums.hpp>
#include <std/Log.hpp>
#include <std/Metadata.hpp>
#include <std/Format.hpp>
#include <sol/sol.hpp>
#include <RuntimeManager.hpp>

using namespace SerpentLua;
using namespace geode::prelude;

SerpentLua::ScriptMetadata* ScriptBuiltin::getMetadata(lua_State* L) {
	return ScriptMetadata::getScriptByState(L);
}

void ScriptBuiltin::entry(lua_State* L) {
	sol::state_view state(L);

	ScriptBuiltin::contexts.push_back(L);
	auto module = state.create_table();

	auto md = ScriptBuiltin::Metadata::entry(state);
	module["ScriptMetadata"] = md["ScriptMetadata"];
	module["PluginMetadata"] = md["PluginMetadata"];
	module["log"] = ScriptBuiltin::Log::entry(state);
	module["playground"] = ScriptBuiltin::Playground::entry(state);
	module["ui"] = ScriptBuiltin::ui::entry(state);
	module["fmt"] = ScriptBuiltin::Format::entry(state);
	module["enums"] = ScriptBuiltin::Enums::entry(state);

	state["serpentlua_modules"]["serpentlua.std"] = module;
}

Result<> ScriptBuiltin::initPlugin() {
	if (ScriptBuiltin::plugin) return Err("Builtin plugin was already initialized.");

	auto mdPath = Mod::get()->getResourcesDir() / "stdpluginmd.json"; // horrible name i know

	auto mdRes = utils::file::readJson(mdPath);
	if (mdRes.isErr()) return Err("Unable to read Builtin plugin metadata: {}", mdRes.unwrapErr());

	auto md = mdRes.unwrap();

	// since stdpluginmd.json can be written to, we have to check each item separately!

	GEODE_UNWRAP_INTO(auto name, md["name"].asString().mapErr([](auto const& err) {
		return fmt::format("Unable to get builtin plugin metadata `name` property: {}", err);
	}));

	GEODE_UNWRAP_INTO(auto id, md["id"].asString().mapErr([](auto const& err) {
		return fmt::format("Unable to get builtin plugin metadata `id` property: {}", err);
	}));

	GEODE_UNWRAP_INTO(auto version, md["version"].asString().mapErr([](auto const& err) {
		return fmt::format("Unable to get builtin plugin metadata `version` property: {}", err);
	}));

	ScriptBuiltin::plugin = SerpentLua::Plugin::create(
		{
			{"name", name},
			{"id", id},
			{"version", version},
		},
		Mod::get(), &ScriptBuiltin::entry
	);

	ScriptBuiltin::plugin->setPlugin();

	return Ok();
}