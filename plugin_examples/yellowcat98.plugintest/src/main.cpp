#include <Geode/Geode.hpp>
#include <yellowcat98.serpentlua/api/SerpentLua.hpp>

using namespace geode::prelude;

$on_mod(Loaded) {
    SerpentLua::api::Plugin::needsToInit(Mod::get());
    SerpentLua::api::Plugin::create({
        {"name", "SerpentLua test plugin"},
        {"id", "yellowcat98.plugintest"},
        {"version", "2.0.0"}
    }, Mod::get(), [](lua_State* L) {
        lua_newtable(L);

        lua_pushcfunction(L, [](lua_State* L) -> int {
            log::info("This is an STUPID plugin.");
            return 0;
        });
        lua_setfield(L, -2, "the_Function");

        lua_pushstring(L, "My cool Varbable.");
        lua_setfield(L, -2, "coolVar");

        lua_getglobal(L, "serpentlua_modules");

        lua_pushvalue(L, -2);
        lua_setfield(L, -2, "yellowcat98.plugintest"); // you can have this ID stored somewhere (if you initialize multiple plugins) but for the sake of simplicity this is enough.
        // also because you get control over the entire lua state please dont fuck up other plugins

        lua_pop(L, 2);
    });
    SerpentLua::api::Plugin::initDone(Mod::get());
}