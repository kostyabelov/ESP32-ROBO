#include "log.h"
#include <utility>

namespace ROBO_log
{
	static std::mutex _mutex;
	static std::string _lines[__lines_quantity]{};
	static int _current_line = 0;
	std::string get()
	{
		std::lock_guard lock(_mutex);
		std::string lines;
		for (int i = 0; i < _current_line; ++i)
		{
			lines += _lines[i];
			lines += __CRLF;
		}
		return lines;
	}
	void write(const std::string& line)
	{
		std::lock_guard lock(_mutex);
		if (__lines_quantity == _current_line)
		{
			for (int j = 1; j < __lines_quantity; ++j)
			{
				_lines[j - 1] = std::move(_lines[j]);
			}
			_lines[__lines_quantity - 1] = line.substr(0, __line_max_length);
		}
		else
		{
			_lines[_current_line++] = line.substr(0, __line_max_length);
		}
	}
}
