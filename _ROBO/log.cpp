#include "log.h"
#include <algorithm>

namespace ROBO_log
{
	static std::mutex mutex;
	static std::string log_lines[LINES_QUANTITY]{};
	static int current_line = 0;
	std::string get()
	{
		std::lock_guard lock(mutex);
		std::string lines;
		for (int i = 0; i < current_line; ++i)
		{
			lines += log_lines[i];
			lines += CRLF;
		}
		return lines;
	}
	void write(const std::string& line)
	{
		std::lock_guard lock(mutex);
		if (LINES_QUANTITY == current_line)
		{
			std::rotate(log_lines, log_lines + 1, log_lines + LINES_QUANTITY);
			log_lines[LINES_QUANTITY - 1].assign(line, 0, LINE_MAX_LENGTH);
		}
		else
		{
			log_lines[current_line++].assign(line, 0, LINE_MAX_LENGTH);
		}
	}
}
