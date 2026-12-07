#pragma once

#include <Geode/Geode.hpp>

namespace SerpentLua {
	struct globals {
		inline static std::vector<geode::Mod*> pluginsYetToLoad;
	};
}