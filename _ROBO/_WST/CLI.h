#pragma once

#include "_ROBO/CLI.h"
#include "_ROBO/_WST/globals.h"
#include "_ROBO/_WST/WST.h"
#include "_ROBO/_WST/settings.h"

class WST_CLI final: public ROBO_CLI
{
	private:
		WST_settings& m_settings;
		WST& m_WST;
		void sh_NVRAM() override;
		void sh_sensors();
		bool sh_section(const std::string& name) override;
		void sh_sections_override() override;
		bool set_parameter(const std::string& name, const std::string& value) override;
		bool set_update_interval(const std::string& value);
		void welcome_2() override;
	public:
		static WST_CLI& instance(WST_settings& settings, WST& WST)
		{
			static WST_CLI value(settings, WST);
			return value;
		}

		WST_CLI(const WST_CLI&) = delete;
		WST_CLI& operator=(const WST_CLI&) = delete;

	private:
		WST_CLI(WST_settings& settings, WST& WST):
			ROBO_CLI(settings),
			m_settings(settings),
			m_WST(WST)
		{}
};
