#pragma once

#include <sol/sol.hpp>

namespace SerpentLua::ScriptBuiltin::Metadata {
	sol::table entry(sol::state_view state);
}