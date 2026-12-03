#pragma once

#include <ScriptMetadata.hpp>
#include <Plugin.hpp>

namespace SerpentLua {
	// this is mainly just universal metadata
	struct DisplayInfo {
		static DisplayInfo createFromScript(void* script, bool isScript);

		std::string name;
		std::string developer;
		std::string id;
		std::string version;
		std::string serpentVersion;
		std::string description;

		std::string path;
		bool script;

		std::variant<ScriptMetadata*, Plugin*> internal; // represents the ScriptMetadata or PluginMetadata
	};
}