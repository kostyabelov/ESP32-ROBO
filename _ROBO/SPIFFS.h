#pragma once

namespace ROBO_SPIFFS
{
	static constexpr auto __base_path = "/SPIFFS";
	static constexpr auto __max_files = 5;
	static constexpr auto __format_if_mount_failed = true;
	void mount();
	bool mounted();
}
