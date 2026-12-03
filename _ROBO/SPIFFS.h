#pragma once

namespace ROBO_SPIFFS
{
	static constexpr auto BASE_PATH = "/SPIFFS";
	static constexpr auto MAX_FILES = 5;
	static constexpr auto FORMAT_IF_MOUNT_FAILED = true;
	void mount();
	bool mounted();
}
