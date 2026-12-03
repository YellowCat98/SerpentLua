#pragma once

#include <Geode/Geode.hpp>

namespace SerpentLua {
	struct ScriptMetadata final {
	public:
		static ScriptMetadata* create(std::map<std::string, std::string>& metadata);
		static geode::Result<ScriptMetadata*, std::string> createFromScript(const asp::fs::Path& scriptPath);
		ScriptMetadata(){}

		static geode::Result<ScriptMetadata*, std::string> getScriptByID(const std::string& id);
		static ScriptMetadata* getScriptByState(lua_State* L); // doesnt need to return a result because if the scriptmetadata doesnt exist then neither should the state (unless it was created manually)

		std::string getName();
		std::string getDeveloper();
		std::string getID();
		std::string getVersion();
		std::string getSerpentVersion();
		std::string getPath();
		std::vector<std::pair<std::string, std::string>> getPlugins();
		std::vector<std::string> getErrors();

		void setPlugins();

	private:
		std::string name;
		std::string id;
		std::string version;
		std::string serpentVersion;
		std::string developer; // HOW the fuck did i forget this for this long
		std::string path;
		std::vector<std::pair<std::string, std::string>> plugins;
		std::string pluginIDstring;
	};
}