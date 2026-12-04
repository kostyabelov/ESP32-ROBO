#pragma once

#include "_ROBO/NVS_storage.h"
#include "_ROBO/settings.h"

class WST_settings: public ROBO_settings
{
	public:
		struct UPDATE_INTERVAL
		{
			static constexpr auto MINIMAL = 1;
			static constexpr auto MAXIMAL = 30;
		};
	private:
		struct data
		{
			uint16_t m_update_interval;
		} m_data{};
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
			add_data_item({sizeof(m_data), reinterpret_cast<uint8_t*>(&m_data)});
		}
};
