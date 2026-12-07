#pragma once

#include <Geode/Geode.hpp>

namespace SerpentLua {
	class Plugin final {
	public:
		static Plugin* create(std::unordered_map<std::string, std::string> metadata, geode::Mod* mod, std::function<void(Plugin*, lua_State*)> entry);

		std::function<void(Plugin*, lua_State*)> getEntry();
		std::string getName();
		std::string getID();
		std::string getVersion();
		geode::Mod* getMod();
		int getLoadCount();

		void setPlugin();

		int loadCount;
	private:
		std::function<void(Plugin*, lua_State*)> entry;

		std::string name;
		std::string id;
		std::string version;
		geode::Mod* mod;

	};
}