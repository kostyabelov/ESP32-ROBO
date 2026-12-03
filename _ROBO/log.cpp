#include "log.h"
#include <utility>

namespace ROBO_log
{
	static std::mutex _mutex;
	static std::string _lines[LINES_QUANTITY]{};
	static int _current_line = 0;
	std::string get()
	{
		std::lock_guard lock(_mutex);
		std::string lines;
		for (int i = 0; i < _current_line; ++i)
		{
			lines += _lines[i];
			lines += CRLF;
		}
		return lines;
	}
	void write(const std::string& line)
	{
		std::lock_guard lock(_mutex);
		if (LINES_QUANTITY == _current_line)
		{
			for (int j = 1; j < LINES_QUANTITY; ++j)
			{
				_lines[j - 1] = std::move(_lines[j]);
			}
			_lines[LINES_QUANTITY - 1] = line.substr(0, LINE_MAX_LENGTH);
		}
		else
		{
			_lines[_current_line++] = line.substr(0, LINE_MAX_LENGTH);
		}
	}
}
