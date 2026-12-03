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
				static constexpr auto SENSORS = "SENSORS";
			};
			struct variables
			{
				static constexpr auto UPDATE_INTERVAL = "UPDATEINTERVAL";
			};
			struct titles
			{
				struct NVRAM
				{
					static constexpr auto UPDATE_INTERVAL = "Update interval (s)";
				};
				struct sensors
				{
					static constexpr auto TEMPERATURE = "Temperature (C)";
					static constexpr auto HUMIDITY = "Humidity (%)";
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
		bool set_update_interval(const std::string& value);
		void welcome_2() override;
	public:
		WST_CLI(WST_settings& settings, WST& WST):
			ROBO_CLI(settings),
			_settings(settings),
			_WST(WST)
		{}
};
