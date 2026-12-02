#pragma once
#include <sol/sol.hpp>
#include <ScriptMetadata.hpp>
#include <Plugin.hpp>

namespace SerpentLua::ScriptBuiltin {
	void entry(Plugin* self, lua_State* L);

	inline SerpentLua::Plugin* plugin = nullptr;

	// things for each specific script
	struct ScriptContext {
		sol::table mainModule;
		lua_State* L;
		ScriptMetadata* metadata;
		ScriptContext() {}
	};

	inline std::unordered_map<lua_State*, ScriptContext> contexts;

	geode::Result<> initPlugin();

	sol::table logging(sol::state_view state);

	ScriptMetadata* getMetadata(lua_State* L);
};