#include <SerpentLua.hpp>
#include <internal/Utility.hpp>
#include <internal/RuntimeManager.hpp>
#include <Geode/Geode.hpp>

using namespace SerpentLua;
using namespace SerpentLua::internal;
using namespace geode::prelude;

std::string ScriptMetadata::getName() {
	return name;
}

std::string ScriptMetadata::getDeveloper() {
	return developer;
}

std::string ScriptMetadata::getID() {
	return id;
}

std::string ScriptMetadata::getVersion() {
	return version;
}

std::string ScriptMetadata::getSerpentVersion() {
	return serpentVersion;
}

std::string ScriptMetadata::getPath() {
	return path;
}

std::vector<std::pair<std::string, std::string>> ScriptMetadata::getPlugins() {
	return plugins;
}

std::vector<std::string> ScriptMetadata::getErrors() {
	return RuntimeManager::get()->getScriptErrors(this->getID());
}

void SerpentLua::ScriptMetadata::setPlugins() {
	if (this->pluginIDstring.empty()) return;
	std::vector<std::pair<std::string, std::string>> pluginIDs;

	std::istringstream iss(this->pluginIDstring);
	std::string plugin;

	while (iss >> plugin) {
		std::string before;
		std::string after;

		auto pos = plugin.find('@');
		if (pos != std::string::npos) {
			before = plugin.substr(0, pos);
			after = plugin.substr(pos + 1);
		} else {
			before = plugin;
			after = "*";
		}

		pluginIDs.push_back({before, after});
	}

	this->plugins = pluginIDs;
}

geode::Result<SerpentLua::ScriptMetadata*, std::string> SerpentLua::ScriptMetadata::getScriptByID(const std::string& id) {
	return SerpentLua::internal::RuntimeManager::get()->getScriptByID(id);
}

SerpentLua::ScriptMetadata* SerpentLua::ScriptMetadata::getScriptByState(lua_State* L) {
	return SerpentLua::internal::RuntimeManager::get()->getScriptByState(L);
}

geode::Result<SerpentLua::ScriptMetadata*, std::string> SerpentLua::ScriptMetadata::createFromScript(const asp::fs::Path& scriptPath) {
	if (!scriptPath.exists()) return Err("Script {} doesn't exist.", *(scriptPath.filename()));
	log::info("Script `{}` creation: Initialized.", *(scriptPath.filename()));
	auto contentsRes = asp::fs::readToString(scriptPath);
	if (contentsRes.isErr()) return Err("Script `{}` creation: Unable to read file: {}", *(scriptPath.filename()), contentsRes.unwrapErr());
	auto contents = contentsRes.unwrap();

	std::vector<std::string> lines;
	size_t count = 0;
	size_t max = 7;

	for (auto line : asp::iter::lines(contents)) {
		lines.push_back(std::string(line));
		++count;
		if (count >= max) break;
	}

	log::info("{}", lines);

	// now to PARSING
	std::map<std::string, std::string> metadata; // turn the lines into a more readable format
	for (auto& line : lines) {
		if (std::all_of(line.begin(), line.end(), [](unsigned char c) {
			return std::isspace(c);
		})) continue;
		auto pair = Utility::parseMetadataEntry(line);
		if (pair == std::pair<std::string, std::string>({})) return Err("Script `{}` metadata: The first {} lines in a script must be metadata.", *(scriptPath.filename()), max+1);

		if (metadata.contains(pair.first)) return Err("Script `{}` metadata: Metadata already contains key {}", *(scriptPath.filename()), pair.first);

		metadata.insert(pair);
	}
	log::debug("Script `{}` metadata: Retrieved metadata, checking metadata validity...", *(scriptPath.filename()));


	// checking for metadata validity
	std::vector<std::string> requiredKeys = {"name", "id", "version", "serpent-version", "developer"};

	for (auto& req : requiredKeys) {
		if (!metadata.contains(req)) return Err("Script `{}` metadata: Metadata is missing `{}` key.", *(scriptPath.filename()), req);
	}

	requiredKeys.push_back("plugins"); // same for this one
	for (const auto& [key, value] : metadata) { // this also disallows things like `--@  developer hello`
		auto it = std::find(requiredKeys.begin(), requiredKeys.end(), key);
		if (it == requiredKeys.end()) return Err("Script `{}` metadata: Unknown Metadata key: {}", *(scriptPath.filename()), key);
	}
	
	// HOW the fuck did i forget this holy fucking SHIT.
	metadata.insert({"path", scriptPath.string()});

	if (scriptPath.stem() != metadata.at("id")) return Err("Script `{}` metadata: Script filename with the extension omitted must match Script ID. ({} != {})", *(scriptPath.filename()), scriptPath.stem(), metadata.at("id"));

	auto res = Utility::handleVersion(metadata.at("version"));
	if (res.isErr()) return Err("Script `{}` metadata: Version cannot be parsed: {}", metadata.at("id"), *(res.err()));

	metadata["version"] = res.unwrap();

	auto serpVerRes = Utility::handleVersion(metadata.at("serpent-version"));
	if (serpVerRes.isErr()) return Err("Plugin {}: Serpent version cannot be parsed: {}", metadata.at("id"), *(serpVerRes.err()));

	metadata["serpent-version"] = serpVerRes.unwrap();

	log::info("{}", metadata);

	log::debug("Script `{}` metadata: Metadata gathered.", *(scriptPath.filename()));

	return Ok(ScriptMetadata::create(metadata));
}

SerpentLua::ScriptMetadata* SerpentLua::ScriptMetadata::create(std::map<std::string, std::string>& metadata) {
	auto ret = new (std::nothrow) SerpentLua::ScriptMetadata();
	if (!ret) return nullptr;

	ret->name = metadata["name"];
	ret->id = metadata["id"];
	ret->version = metadata["version"];
	ret->serpentVersion = metadata["serpent-version"];
	ret->path = metadata["path"];
	if (metadata.contains("plugins")) ret->pluginIDstring = metadata["plugins"];
	else ret->pluginIDstring = "";
	ret->developer = metadata["developer"];
	ret->setPlugins();

	return ret;
}