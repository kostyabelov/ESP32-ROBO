#pragma once

#include "_ROBO/CLI.h"
#include "_ROBO/_HOME/home.h"
#include "_ROBO/_HOME/settings.h"

class HOME_CLI: public ROBO_CLI
{
	private:
		HOME_settings& m_settings;
		HOME& m_home;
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
			m_settings(settings),
			m_home(home)
	{}
};
