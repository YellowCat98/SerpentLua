#pragma once

#include <Geode/Geode.hpp>

namespace SerpentLua {
	struct Utility {
		static bool versionInfoCompare(const geode::VersionInfo& first, const geode::VersionInfo& second);
		static geode::Result<std::string, std::string> handleVersion(const std::string& version); // parses version and adds a leading V

		static std::pair<std::string, std::string> parseMetadataEntry(std::string metadata);
	};
}