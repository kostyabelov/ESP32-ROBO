#pragma once

#include "../settings.h"
#include "../flag.h"

class HOME_settings: public ROBO_settings
{
	public:
		struct s_fields
		{
			inline static ROBO_flag display_mode{};
			inline static ROBO_flag display_detect_range{};
			inline static ROBO_flag display_delay{};
		};
		struct DISPLAY_MODES
		{
			static constexpr auto OFF{0};
			static constexpr auto ON{1};
			static constexpr auto AUTOMATIC{2};
		};
		static constexpr uint16_t MINIMAL_DISPLAY_DETECT_RANGE{20};
		static constexpr uint16_t MAXIMAL_DISPLAY_DETECT_RANGE{900};
		static constexpr uint8_t MINIMAL_DISPLAY_DELAY{3};
		static constexpr uint8_t MAXIMAL_DISPLAY_DELAY{60};
	private:
		static constexpr auto TAG{"HOME_settings"};
		struct s_data
		{
			struct SIZES
			{
                static constexpr auto MQTT_WST_UNIT{16};
			};
            char m_MQTT_WST_unit[SIZES::MQTT_WST_UNIT];
			uint8_t m_display_mode;
			uint16_t m_display_detect_range;
			uint8_t m_display_delay;
		} m_data{};
		void correct_display_mode();
		void correct_display_detect_range();
		void correct_display_delay();
	protected:
		void correct_data() override;
	public:
		std::string MQTT_WST_unit();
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
			add_data_item({sizeof(m_data), reinterpret_cast<uint8_t*>(&m_data)});
		}
};
