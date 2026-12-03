#include <Geode/loader/EventExport.hpp>
#include <lua.hpp>

#undef MY_MOD_ID

#define MY_MOD_ID "yellowcat98.serpentlua"

namespace SerpentLua::api {
    GEODE_EVENT_EXPORT(geode::Result<>, createPlugin, (std::unordered_map<std::string, std::string> metadata, std::function<void(lua_State*)> entry), (metadata, entry));
}