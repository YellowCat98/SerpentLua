#pragma once

#include <Geode/Geode.hpp>
#include <PluginMetadata.hpp>

namespace SerpentLua {
	class Plugin final {
	public:
		static geode::Result<Plugin*, std::string> create(PluginMetadata* metadata, std::function<void(lua_State*)> onScriptLoaded);
		std::function<void(lua_State*)> getEntry();

		void setPlugin();
		int loadCount;
		PluginMetadata* metadata;
	private:
		std::function<void(lua_State*)> entry;
	};
}