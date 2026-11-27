#include "log.h"

namespace ROBO_log
{
	std::mutex _mutex;
	std::string _lines[__lines_quantity] = {};
	int current_line = 0;
	std::string get()
	{
		std::lock_guard lock(_mutex);
		std::string lines;
		for (int i = 0; i < current_line; ++i)
		{
			lines += _lines[i] + __CRLF;
		}
		return lines;
	}
	void write(const std::string& line)
	{
		std::lock_guard lock(_mutex);
		if (__lines_quantity == current_line)
		{
			for (int j = 1; j < __lines_quantity; ++j)
			{
				_lines[j - 1] = _lines[j];
			}
			_lines[__lines_quantity - 1] = line.substr(0, __line_max_length);
		}
		else
		{
			_lines[current_line++] = line.substr(0, __line_max_length);
		}
	}
}
