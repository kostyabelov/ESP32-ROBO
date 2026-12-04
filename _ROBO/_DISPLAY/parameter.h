#pragma once

#include "_ROBO/_DISPLAY/thread.h"
#include "_ROBO/std.h"

class ROBO_DISPLAY_parameter: public ROBO_DISPLAY_thread
{
	public:
		struct s_configuration
		{
			struct
			{
				ROBO_IPS_240x240::position_t m_position_X{0};
				ROBO_IPS_240x240::position_t m_position_Y{0};
				ROBO_IPS_240x240::font_t m_font{ROBO_IPS_240x240::FONT_6X8};
				uint8_t m_font_scale{2};
				ROBO_IPS_240x240::color_t m_color{ROBO_IPS_240x240::COLOR_MAIN};
				int m_length{0};
				char m_character_zero{'\0'};
				std::string m_text{};
			} m_header{};
			struct
			{
				ROBO_IPS_240x240::position_t m_position_X{-1};
				ROBO_IPS_240x240::position_t m_position_Y{-1};
				ROBO_IPS_240x240::font_t m_font{ROBO_IPS_240x240::FONT_6X8};
				uint8_t m_font_scale{2};
				ROBO_IPS_240x240::color_t m_color{ROBO_IPS_240x240::COLOR_MAIN};
				ROBO_IPS_240x240::color_t m_color_none{ROBO_IPS_240x240::COLOR_RED};
				int m_length{0};
				char m_character_zero{'\0'};
				char m_character_none{'-'};
				string_optional_t m_text{std::nullopt};
			} m_value{};
			bool m_visible{true};
			bool m_disabled{false};
		};
	private:
		static constexpr auto TAG = "ROBO_DISPLAY_parameter";
		s_configuration m_configuration;
		bool m_header_changed{true};
		bool m_value_changed{true};
		bool m_update{false};
		void clear();
		void display_header();
		void display_value();
	public:
		inline void set_header(const std::string& header)
		{
			m_header_changed |= header != m_configuration.m_header.m_text;
			m_configuration.m_header.m_text = header;
		}
		inline void set_header_color(const ROBO_IPS_240x240::color_t color)
		{
			m_header_changed |= color != m_configuration.m_header.m_color;
			m_configuration.m_header.m_color = color;
		}
		inline void set_value(const string_optional_t& value)
		{
			m_value_changed |= value != m_configuration.m_value.m_text;
			m_configuration.m_value.m_text = value;
		}
		inline void set_value_color(const ROBO_IPS_240x240::color_t color)
		{
			m_value_changed |= color != m_configuration.m_value.m_color;
			m_configuration.m_value.m_color = color;
		}
		inline void set_value_color_none(const ROBO_IPS_240x240::color_t color_none)
		{
			m_value_changed |= color_none != m_configuration.m_value.m_color_none;
			m_configuration.m_value.m_color_none = color_none;
		}
		void set_visible(const bool visible = true);
		void set_disabled(const bool disabled = true);
		esp_err_t initialize() override
		{
			process_raw();
			return ESP_OK;
		}
		void process_raw() override;
		ROBO_DISPLAY_parameter(ROBO_settings& settings, ROBO_IPS_240x240& IPS_240x240, const s_configuration& configuration):
			ROBO_DISPLAY_thread(settings, IPS_240x240),
			m_configuration(configuration)
		{
			if (-1 == m_configuration.m_value.m_position_X)
			{
				m_configuration.m_value.m_position_X = m_configuration.m_header.m_position_X + ROBO_IPS_240x240::font_width_scaled(m_configuration.m_header.m_font, m_configuration.m_header.m_font_scale) * m_configuration.m_header.m_length;
			}
			if (-1 == m_configuration.m_value.m_position_Y)
			{
				m_configuration.m_value.m_position_Y = m_configuration.m_header.m_position_Y;
			}
		}
};
