#pragma once

#include "_ROBO/NVS_storage.h"
#include "_ROBO/settings.h"

class WST_settings: public ROBO_settings
{
	public:
		struct __update_interval
		{
			static constexpr auto minimal = 1;
			static constexpr auto maximal = 30;
		};
	private:
		struct data
		{
			uint16_t _update_interval;
		} _data{};
		void correct_update_interval();
	public:
		uint16_t update_interval() const;
		void set_update_interval(const uint16_t update_interval);
	private:
		void correct_data() override;
	public:
		WST_settings(ROBO_NVS_storage& NVS_storage):
			ROBO_settings(NVS_storage)
		{
			add_data_item({sizeof(_data), reinterpret_cast<uint8_t*>(&_data)});
		}
};
