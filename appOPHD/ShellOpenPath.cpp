#include "ShellOpenPath.h"

//#include <string_view>
//#include <cstdlib>
#include <tuple>

#if defined(_WIN32)
	#define WIN32_LEAN_AND_MEAN
	#include <windows.h>
	#include <shellapi.h>
#endif


namespace
{
	#if defined(_WIN32)
	#elif defined(__APPLE__)
		constexpr const std::string_view ShellOpenCommand{"open"};
	#elif defined(__linux__) || defined(__FreeBSD__)
		constexpr const std::string_view ShellOpenCommand{"xdg-open"};
	#else
		#pragma message("Constant `ShellOpenCommand` not defined for the current platform.")
	#endif
}


void shellOpenPath(const std::string& path)
{
	#if defined(_WIN32)
		std::ignore = ShellExecuteA(nullptr, "explore", path.c_str(), nullptr, nullptr, SW_NORMAL);
	#else
		// Explicitly ignore implementation defined return value
		std::ignore = std::system((std::string{ShellOpenCommand} + " " + "\"" + path + "\"").c_str());
	#endif
}
