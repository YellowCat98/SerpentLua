#pragma once

#include <sol/sol.hpp>
#include <asp/fs.hpp>

namespace SerpentLua::ScriptBuiltin::Playground {
	sol::table entry(sol::state_view state); 

	geode::Result<asp::fs::Path> resolvePath(const std::string& path);
	geode::Result<std::string> reverseResolvePath(const std::string& path);
	geode::Result<void, std::string> DidHeSayThatHisLastNameIsBurger(const asp::fs::Path& path);

	inline std::unordered_map<std::string, asp::fs::Path> schemes;
	struct File final {
		static File create(const std::string& path, bool readOnly);

		std::string read();
		void write(const std::string& what);
		void append(const std::string& what);
		int erase();

		bool hasErrs();
		std::string getErr(int index); // yes this index starts at 1 so that we stay faithful to lua's shitty shit
		int errSize();

		std::string getPath();
		std::string getName(bool withExtension);
	private:
		std::vector<std::string> errs;
		std::string path; // i really dont want to wrap sol2 around asp::fs::Path
		// TODO: try to do somethin with this here
		bool readOnly;
		bool failed;
	};

	// Represents a directory pretty much!
	// naming it Folder instead of Dir because thats what roblox uses!
	struct Folder final {
	public:
		static Folder create(const std::string& path);

		sol::table items(sol::this_state ts);

		bool exists(const std::string& item);

		int erase();

		bool hasErrs();
		std::string getErr(int index);
		int errSize();

		std::string getPath();
		std::string getName();

	private:
		std::vector<std::string> errs;
		bool failed;
		std::string path;
	};
}