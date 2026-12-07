#pragma once
#include <Geode/loader/EventExport.hpp>
#include <lua.hpp>

#undef MY_MOD_ID

#define MY_MOD_ID "yellowcat98.serpentlua"

namespace SerpentLua::api {
    struct Plugin {
        /**
         * @brief Creates a plugin and registers it within SerpentLua's plugin manager.
         *
         * The plugin doesn't initialize if missing metadata keys.
         *
         * @param metadata The metadata for the plugin, must have the three keys: `name`, `id`, and `version`.
         * @param mod The mod that is creating the plugin, this should normally be Mod::get()
         * @param entry The function that gets called after a script's Lua state is initialized. This function should bind or set the states for the script.
        */
        GEODE_EVENT_EXPORT_MEMBER_STATIC(void, create, (std::unordered_map<std::string, std::string> metadata, geode::Mod* mod, std::function<void(lua_State*)> entry), (metadata, mod, entry));

        /**
         * @brief Returns the name of the plugin.
         *
         * @param id The ID of the plugin.
         *
         * @returns std::string the name of the plugin. Returns "" if the plugin doesn't exist at all.
        */
        GEODE_EVENT_EXPORT_MEMBER_STATIC(std::string, getName, (const std::string& id), (id));

        /**
         * @brief Returns the version of the plugin.
         *
         * @param id The ID of the plugin.
         *
         * @returns std::string the version of the plugin. Returns "" when the plugin doesn't exist at all.
        */
        GEODE_EVENT_EXPORT_MEMBER_STATIC(std::string, getVersion, (const std::string& id), (id));

        /**
         * @brief Returns how many scripts use the plugin.
         *
         * @param id The ID of the plugin.
         *
         * @returns int The number of scripts that use the plugin. Will return -1 if the plugin doesn't exist at all.
        */
        GEODE_EVENT_EXPORT_MEMBER_STATIC(int, getLoadCount, (const std::string& id), (id));

        /**
         * @brief Marks a Mod that it needs to initialize plugins.
         * 
         * @param mod The mod. Should be Mod::get() most of the time.
        */
        GEODE_EVENT_EXPORT_MEMBER_STATIC(void, needsToInit, (geode::Mod* mod), (mod));

        /**
         * @brief Marks a Mod as finished creating all of its plugins.
         *
         * @param mod The mod. Should be Mod::get() most of the time.
        */
        GEODE_EVENT_EXPORT_MEMBER_STATIC(void, initDone, (geode::Mod* mod), (mod));
    };

    struct Script {
        /**
         * @brief Gets a script's lua state through ID.
         *
         * @param id The script's ID.
        */
        GEODE_EVENT_EXPORT_MEMBER_STATIC(lua_State*, getLuaState, (const std::string& id), (id));

        /**
         * @brief Gets a script's ID through lua state.
         *
         * @param id The script's lua state.
        */
        GEODE_EVENT_EXPORT_MEMBER_STATIC(std::string, getID, (lua_State* state), (state));

        /**
         * @brief Gets a script's name through ID.
         *
         * @param id The script's ID.
        */
        GEODE_EVENT_EXPORT_MEMBER_STATIC(std::string, getName, (const std::string& id), (id));

        /**
         * @brief Gets a script's developer through ID.
         *
         * @param id The script's ID.
        */
        GEODE_EVENT_EXPORT_MEMBER_STATIC(std::string, getDeveloper, (const std::string& id), (id));

        /**
         * @brief Gets a script's version through ID.
         *
         * @param id The script's ID.
        */
        GEODE_EVENT_EXPORT_MEMBER_STATIC(std::string, getVersion, (const std::string& id), (id));

        /**
         * @brief Gets the version of SerpentLua that a script depends on through ID.
         *
         * @param id The script's ID.
        */
        GEODE_EVENT_EXPORT_MEMBER_STATIC(std::string, getSerpentVersion, (const std::string& id), (id));

        /**
         * @brief Gets a script's path through ID.
         *
         * @param id The script's ID.
        */
        GEODE_EVENT_EXPORT_MEMBER_STATIC(std::string, getPath, (const std::string& id), (id));
    };
}