#pragma once
#include <Geode/loader/EventExport.hpp>
#include <lua.hpp>

#undef MY_MOD_ID

#define MY_MOD_ID "yellowcat98.serpentlua"

namespace SerpentLua::api {
    /**
     * @brief Creates a plugin and registers it within SerpentLua's plugin manager.
     *
     * @param metadata The metadata for the plugin, must have the three keys: `name`, `id`, and `version`.
     * @param mod The mod that is creating the plugin, this should normally be Mod::get()
     * @param entry The function that gets called after a script's Lua state is initialized. This function should bind or set the states for the script.
    */
    GEODE_EVENT_EXPORT(void, createPlugin, (std::unordered_map<std::string, std::string> metadata, geode::Mod* mod, std::function<void(lua_State*)> entry), (metadata, mod, entry));
}