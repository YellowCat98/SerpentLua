#define GEODE_DEFINE_EVENT_EXPORTS
#include <api/SerpentLua.hpp>
#include <Plugin.hpp>

using namespace SerpentLua;

void api::createPlugin(std::unordered_map<std::string, std::string> metadata, geode::Mod *mod, std::function<void (lua_State *)> entry) {
    if (!(metadata.contains("name") && metadata.contains("id") && metadata.contains("version"))) return;

    auto plugin = Plugin::create(metadata, mod, std::move(entry));
    plugin->setPlugin();
}