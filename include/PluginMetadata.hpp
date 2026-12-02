#pragma once

#include <Geode/Geode.hpp>

namespace SerpentLua {
	struct PluginMetadata final {
	public:
		static PluginMetadata* create(std::map<std::string, std::string> metadata);
		static PluginMetadata* createFromMod(geode::Mod* mod);

		std::string getName();
		std::string getDeveloper();
		std::string getID();
		std::string getVersion();
		std::string getSerpentVersion();
		bool isLoaded();

	private:
		std::string name;
		std::string developer;
		std::string id;
		std::string version;
		std::string serpentVersion;
		bool loaded;
	};
}