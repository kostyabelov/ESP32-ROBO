#pragma once

#include "_ROBO/CLI.h"
#include "_ROBO/_HOME/home.h"
#include "_ROBO/_HOME/settings.h"

class HOME_CLI: public ROBO_CLI
{
	private:
		struct __HOME
		{
			struct variables
			{
				static constexpr auto MQTT_WST_UNIT = "MQTTWSTUNIT";
				static constexpr auto DISPLAY_MODE = "DISPLAYMODE";
				static constexpr auto DISPLAY_DETECT_RANGE = "DISPLAYDETECTRANGE";
				static constexpr auto DISPLAY_DELAY = "DISPLAYDELAY";
			};
			struct titles
			{
				struct NVRAM
				{
					static constexpr auto MQTT_WST_UNIT = "MQTT WST unit";
					static constexpr auto DISPLAY_MODE = "Display mode";
					static constexpr auto DISPLAY_DETECT_RANGE = "Display detect range (cm)";
					static constexpr auto DISPLAY_DELAY = "Display delay (sec)";
				};
			};
		};
		HOME_settings& _settings;
		HOME& _home;
		void set_MQTT_WST_unit(const std::string& value);
		bool set_display_mode(const std::string& value);
		bool set_display_detect_range(const std::string& value);
		bool set_display_delay(const std::string& value);
	protected:
		virtual void sh_NVRAM() override;
		bool set_parameter(const std::string& parameter, const std::string& value) override;
	public:
		HOME_CLI(HOME_settings& settings, HOME& home):
			ROBO_CLI(settings),
			_settings(settings),
			_home(home)
	{}
};
