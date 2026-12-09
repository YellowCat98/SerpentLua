#pragma once
#include <sol/sol.hpp>
#include <ScriptMetadata.hpp>
#include <Plugin.hpp>

namespace SerpentLua::ScriptBuiltin {
	void entry(lua_State* L);

	inline SerpentLua::Plugin* plugin = nullptr;

	inline std::vector<lua_State*> contexts;

	geode::Result<> initPlugin();

	sol::table logging(sol::state_view state);

	ScriptMetadata* getMetadata(lua_State* L);
};