#include <Utility.hpp>

using namespace SerpentLua;
using namespace geode::prelude;

bool Utility::versionInfoCompare(const geode::VersionInfo& first, const geode::VersionInfo& second) {
    if (first.getMajor() != second.getMajor()) return false;
    if (second.getMinor() < first.getMinor()) return false;

    return true;
}

geode::Result<std::string, std::string> Utility::handleVersion(const std::string& version) {
    auto res = VersionInfo::parse(version);
    if (res.isErr()) return Err(*(res.err()));

    return Ok(res.unwrap().toVString());
}

std::pair<std::string, std::string> Utility::parseMetadataEntry(std::string line) {
	if (line.rfind("--@", 0) != 0) return std::pair<std::string, std::string>({});
	line.erase(0,3);

	// first tings first remove trailing whitespace
	while (!line.empty() && std::isspace(static_cast<unsigned char>(line.back()))) {
		line.pop_back();
	}
	
	std::string key, value; // now we separate the data!
	
	auto pos = line.find(' '); // keys and values are separated with SPACES

	if (pos != std::string::npos) {
		key = line.substr(0, pos);
		value = line.substr(pos + 1);
	} else {
		key = line;
		value = "";
	}
	return {key, value};
}