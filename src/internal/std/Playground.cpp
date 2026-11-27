#include <asp/fs/DirectoryIterator.hpp>
#include <internal/std/Playground.hpp>
#include <internal/std/PluginEntry.hpp>
#include <sstream>

using namespace SerpentLua::internal;
using namespace geode::prelude;

geode::Result<asp::fs::Path> ScriptBuiltin::Playground::resolvePath(const std::string& path) {
	std::size_t pos = path.find("://");
	if (pos != std::string::npos) {
		std::string before = path.substr(0, pos);
		std::string after = path.substr(pos + 3);

		if (!ScriptBuiltin::Playground::schemes.contains(before)) {
			return Err("Unrecognized scheme: {}", before);
		}

		auto base = ScriptBuiltin::Playground::schemes.at(before);

		auto fullPath = base / after;

		return Ok(fullPath);
	}

	return Err("Invalid playground syntax.");
}

geode::Result<std::string> ScriptBuiltin::Playground::reverseResolvePath(const std::string& path) {
	auto coolerPath = asp::fs::Path(path);
	auto coolerComponents = coolerPath.components().collect();

	for (const auto& [k, v] : ScriptBuiltin::Playground::schemes) {
		auto vComponents = v.components().collect();

		auto [coolerIt, vIt] = std::mismatch(coolerComponents.begin(), coolerComponents.end(), vComponents.begin(), vComponents.end());

		if (vIt != vComponents.end()) continue;

		if (coolerIt != coolerComponents.end() && std::distance(coolerComponents.begin(), coolerIt) < std::distance(vComponents.begin(), vComponents.end())) continue;

		asp::fs::Path remainder;
		for (; coolerIt != coolerComponents.end(); ++coolerIt) {
			remainder /= *coolerIt;
		}

		return Ok(fmt::format("{}://{}", k, remainder));
	}

	return Err("Cannot reverse resolve path.");
}

geode::Result<void, std::string> ScriptBuiltin::Playground::DidHeSayThatHisLastNameIsBurger(const asp::fs::Path& path) {
	if (path.isSymlink()) {
		return Err("playground does not allow symbolic links.");
	}

	for (auto part : path.components().collect()) {
		if (part == ".." || part == ".") {
			return Err("playground does not allow `{}`.", part);
		}
	}

	return Ok();
}

ScriptBuiltin::Playground::File ScriptBuiltin::Playground::File::create(const std::string& path, bool readOnly) {
	auto file = ScriptBuiltin::Playground::File();
	file.readOnly = readOnly;

	auto result = ScriptBuiltin::Playground::resolvePath(path);

	if (result.isErr()) {
		file.errs.push_back(*(result.err()));
		file.failed = true;
		return file;
	}

	asp::fs::Path thePath = result.unwrap();
	file.path = thePath.string();

	auto check = ScriptBuiltin::Playground::DidHeSayThatHisLastNameIsBurger(thePath);
	if (check.isErr()) {
		file.errs.push_back(*(check.err()));
		file.failed = true;
		return file;
	}

	if (!asp::fs::exists(thePath)) {
		auto result = asp::fs::createDirAll(*(thePath.parent()));
		if (result.isErr()) {
			file.errs.push_back(*(result.err()));
			return file;
		}
		auto fileRes = asp::fs::File::create(thePath);
		if (fileRes.isErr()) {
			file.failed = true;
			file.errs.push_back(fmt::format("Failed to open file: {}", fileRes.unwrapErr()));
			return file;
		}
	}

	return file;
}

bool ScriptBuiltin::Playground::File::hasErrs() {
	return !errs.empty();
}

std::string ScriptBuiltin::Playground::File::getErr(int index) {
	if (index < 1 || index > errs.size()) return std::string("");
	return errs[index - 1];
}

int ScriptBuiltin::Playground::File::errSize() {
	return errs.size();
}

std::string ScriptBuiltin::Playground::File::read() {
	if (failed) return std::string("");
	std::ifstream file(path);
	std::stringstream buffer;

	buffer << file.rdbuf();

	return buffer.str();
}

void ScriptBuiltin::Playground::File::write(const std::string& what) {
	if (failed) return;
	if (readOnly) return; // i am limited by lua's lack of geode::Result and i dont want to wrap around it
	std::ofstream file(path);

	file << what;
}

void ScriptBuiltin::Playground::File::append(const std::string& what) {
	if (failed) return;
	if (readOnly) return;
	// i was just gonna do write(read() + what) but apparently thats bad on memory
	std::ofstream file(path, std::ios::app);

	file << what;
}

int ScriptBuiltin::Playground::File::erase() {
	if (failed) return 1;

	if (asp::fs::remove(asp::fs::Path(path)).isErr()) return 1;

	return 0;
}

std::string ScriptBuiltin::Playground::File::getPath() {
	if (failed) return "";
	return path;
}

std::string ScriptBuiltin::Playground::File::getName(bool withExtension) {
	if (failed) return "";
	return withExtension ? asp::fs::Path(path).filename()->string() : std::string(*(asp::fs::Path(path).filename()->stem()));
}

ScriptBuiltin::Playground::Folder ScriptBuiltin::Playground::Folder::create(const std::string& path) {
	auto folder = ScriptBuiltin::Playground::Folder();

	auto result = ScriptBuiltin::Playground::resolvePath(path);

	if (result.isErr()) {
		folder.errs.push_back(*(result.err()));
		folder.failed = true;
		return folder;
	}

	auto thePath = result.unwrap();
	folder.path = thePath.string();

	auto check = ScriptBuiltin::Playground::DidHeSayThatHisLastNameIsBurger(thePath);
	if (check.isErr()) {
		folder.errs.push_back(*(check.err()));
		folder.failed = true;
		return folder;
	}

	if (!asp::fs::exists(thePath)) {
		auto result = utils::file::createDirectoryAll(thePath);
		if (result.isErr()) {
			folder.errs.push_back(*(result.err()));
			return folder;
		}
	}

	return folder;
}

bool ScriptBuiltin::Playground::Folder::exists(const std::string& item) {
	return asp::fs::exists(asp::fs::Path(path) / item);
}

int ScriptBuiltin::Playground::Folder::erase() {
	if (failed) return 1;

	if (asp::fs::removeDirAll(asp::fs::Path(path)).isErr()) return 1;

	return 0;
}

// this function passes this_state so we can get the state from it
sol::table ScriptBuiltin::Playground::Folder::items(sol::this_state ts) {
	sol::state_view state(ts);

	if (failed) return state.create_table(); // anything that uses the path has to check if it failed since nothing here checks that

	auto list = state.create_table();

	auto iter = asp::fs::iterDir(asp::fs::Path(path));
	if (iter.isErr()) {
		log::error("[PLAYGROUND] Failed to create directory iterator: {}", iter.unwrapErr());
		return state.create_table();
	}
	int index = 1;
	for (const auto& result : iter.unwrap()) {
		if (result.isErr()) {
			log::error("[PLAYGROUND] Iterator entry returned error: {}", result.unwrapErr());
			return state.create_table();
		}
		auto entry = result.unwrap();
	
		auto item = entry.path;

		std::string type = item.isDir() ? "folder" : "file";

		auto reverseResult = ScriptBuiltin::Playground::reverseResolvePath(item.string());
		if (reverseResult.isErr()) {
			log::error("[PLAYGROUND] Failed to reverse resolve path: {}", *(reverseResult.err()));
			return state.create_table();
		}

		auto resolved = reverseResult.unwrap();

		auto table = state.create_table();
		table["type"] = type;
		table["item"] = resolved;

		list[index++] = table;
	}

	return list;
}

bool ScriptBuiltin::Playground::Folder::hasErrs() {
	return !errs.empty();
}

std::string ScriptBuiltin::Playground::Folder::getErr(int index) {
	if (index < 1 || index > errs.size()) return std::string("");
	return errs[index - 1];
}

int ScriptBuiltin::Playground::Folder::errSize() {
	return errs.size();
}

std::string ScriptBuiltin::Playground::Folder::getPath() {
	if (failed) return "";
	return path;
}

std::string ScriptBuiltin::Playground::Folder::getName() {
	if (failed) return "";
	return asp::fs::Path(path).filename()->string();
}

sol::table ScriptBuiltin::Playground::entry(sol::state_view state) {
	auto table = state.create_table();
	lua_State* L = state;

	auto scriptDir = Mod::get()->getConfigDir() / "playground" / ScriptBuiltin::getMetadata(L)->getID();
	if (!asp::fs::exists(scriptDir)) {
		auto result = utils::file::createDirectoryAll(scriptDir);
		if (result.isErr()) {
			log::error("[PLAYGROUND]: Couldn't create script directory for {}.\nErr: {}", ScriptBuiltin::getMetadata(L)->getName(), *(result.err()));
		}
	}

	auto saveDir = Mod::get()->getSaveDir() / "playground" / ScriptBuiltin::getMetadata(L)->getID();
	if (!asp::fs::exists(saveDir)) {
		auto result = utils::file::createDirectoryAll(saveDir);
		if (result.isErr()) {
			log::error("[PLAYGROUND]: Couldn't create script directory for {}.\nErr: {}", ScriptBuiltin::getMetadata(L)->getName(), *(result.err()));
		}
	}

	ScriptBuiltin::Playground::schemes = {
		{"script", scriptDir},
		{"user", saveDir}
	};

	table.new_usertype<ScriptBuiltin::Playground::File>("File", sol::no_constructor,
		"create", &File::create,
		"read", &File::read,
		"erase", &File::erase,
		"append", &File::append, // it looks like a staircase!
		"write", &File::write,
		"hasErrs", &File::hasErrs, 
		"errSize", &File::errSize,
		"getErr", &File::getErr,
		"getPath", &File::getPath,
		"getName", sol::overload(
			[](File& self, bool withExtension) {
				return self.getName(withExtension);
			},
			[](File& self) {
				return self.getName(true);
			}
		)
	);

	table.new_usertype<ScriptBuiltin::Playground::Folder>("Folder", sol::no_constructor,
		"create", &Folder::create,
		"items", &Folder::items,
		"exists", &Folder::exists,
		"hasErrs", &Folder::hasErrs, // it looks like a staircase again!
		"getErr", &Folder::getErr,
		"errSize", &Folder::errSize,
		"erase", &Folder::erase,
		"getPath", &Folder::getPath,
		"getName", &Folder::getName
	);

	return table;
}