#pragma once

#include "../settings.h"
#include "../flag.h"

class HOME_settings: public ROBO_settings
{
	public:
		struct __fields
		{
			static ROBO_flag display_mode;
			static ROBO_flag display_detect_range;
			static ROBO_flag display_delay;
		};
		struct __display_modes
		{
			static constexpr auto off = 0;
			static constexpr auto on = 1;
			static constexpr auto automatic = 2;
		};
		static constexpr auto __minimal_display_detect_range = 20;
		static constexpr auto __maximal_display_detect_range = 900;
		static constexpr auto __minimal_display_delay = 3;
		static constexpr auto __maximal_display_delay = 60;
	private:
		static constexpr auto __TAG = "HOME_settings";
		struct __data
		{
			struct sizes
			{
                static constexpr auto MQTT_WST_unit = 16;
			};
            char _MQTT_WST_unit[sizes::MQTT_WST_unit];
			uint8_t _display_mode;
			uint16_t _display_detect_range;
			uint8_t _display_delay;
		} _data;
		void correct_display_mode();
		void correct_display_detect_range();
		void correct_display_delay();
	protected:
		void correct_data() override;
	public:
		const std::string MQTT_WST_unit();
		void set_MQTT_WST_unit(const std::string& MQTT_WST_unit);
		uint8_t display_mode();
		void set_display_mode(const uint8_t display_mode);
		void toggle_display_mode();
		uint16_t display_detect_range();
		void set_display_detect_range(const uint16_t display_detect_range);
		uint8_t display_delay();
		void set_display_delay(const uint8_t display_delay);
		void process_raw() override
		{
			ROBO_settings::process_raw();
		}
		HOME_settings(ROBO_NVS_storage& NVS_storage):
			ROBO_settings(NVS_storage)
		{
			add_data_item({sizeof(_data), reinterpret_cast<uint8_t*>(&_data)});
		}
};
