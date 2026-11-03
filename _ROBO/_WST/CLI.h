#pragma once

#include "_ROBO/CLI.h"
#include "_ROBO/_WST/globals.h"
#include "_ROBO/_WST/WST.h"
#include "_ROBO/_WST/settings.h"

class WST_CLI: public ROBO_CLI
{
	private:
		struct __WST
		{
			struct sections
			{
				static constexpr auto sensors = "SENSORS";
			};
			struct variables
			{
                static constexpr auto update_interval = "UPDATEINTERVAL";
			};
			struct titles
			{
				struct NVRAM
				{
					static constexpr auto update_interval = "Update interval (s)";
				};
				struct sensors
				{
					static constexpr auto temperature = "Temperature (C)";
					static constexpr auto humidity = "Humidity (%)";
				};
			};
		};
		WST_settings& _settings;
		WST& _WST;
		void sh_NVRAM() override;
		void sh_sensors();
		bool sh_section(const std::string& name) override;
		void sh_sections_override() override;
		bool set_parameter(const std::string& name, const std::string& value) override;
		void set_update_interval(const std::string& value);
		void welcome_2() override;
	public:
		WST_CLI(WST_settings& settings, WST& WST):
			ROBO_CLI(settings),
			_settings(settings),
			_WST(WST)
	{}
};
