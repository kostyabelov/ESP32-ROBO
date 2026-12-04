#include "parameter.h"

void ROBO_DISPLAY_parameter::clear()
{
	if (m_update)
	{
		if (m_configuration.m_header.m_length > 0)
		{
			m_IPS_240x240.set_font(m_configuration.m_header.m_font);
			m_IPS_240x240.set_font_scale(m_configuration.m_header.m_font_scale);
			m_IPS_240x240.set_position(m_configuration.m_header.m_position_X, m_configuration.m_header.m_position_Y);
			for (int i = 0; i < m_configuration.m_header.m_length; ++i)
			{
				m_IPS_240x240.print(m_configuration.m_header.m_character_zero);
			}
		}
		if (m_configuration.m_value.m_length > 0)
		{
			m_IPS_240x240.set_font(m_configuration.m_value.m_font);
			m_IPS_240x240.set_font_scale(m_configuration.m_value.m_font_scale);
			m_IPS_240x240.set_position(m_configuration.m_value.m_position_X, m_configuration.m_value.m_position_Y);
			for (int i = 0; i < m_configuration.m_value.m_length; ++i)
			{
				m_IPS_240x240.print(m_configuration.m_value.m_character_zero);
			}
		}
	}
}

void ROBO_DISPLAY_parameter::display_header()
{
	if (m_configuration.m_header.m_length == 0)
	{
		m_header_changed = false;
		return;
	}
	if (m_header_changed || m_update)
	{
		m_IPS_240x240.set_font(m_configuration.m_header.m_font, m_configuration.m_disabled);
		m_IPS_240x240.set_font_scale(m_configuration.m_header.m_font_scale);
		m_IPS_240x240.set_position(m_configuration.m_header.m_position_X, m_configuration.m_header.m_position_Y);
		m_IPS_240x240.set_color(m_configuration.m_header.m_color);
		std::string text = m_configuration.m_header.m_text.substr(0, m_configuration.m_header.m_length);
		text.resize(m_configuration.m_header.m_length, m_configuration.m_header.m_character_zero);
		m_IPS_240x240.print(text);
		m_header_changed = false;
	}
}

void ROBO_DISPLAY_parameter::display_value()
{
	if (m_configuration.m_value.m_length == 0)
	{
		m_value_changed = false;
		return;
	}
	if (m_value_changed || m_update)
	{
		m_IPS_240x240.set_font(m_configuration.m_value.m_font, m_configuration.m_disabled);
		m_IPS_240x240.set_font_scale(m_configuration.m_value.m_font_scale);
		m_IPS_240x240.set_position(m_configuration.m_value.m_position_X, m_configuration.m_value.m_position_Y);
		if (m_configuration.m_value.m_text)
		{
			m_IPS_240x240.set_color(m_configuration.m_value.m_color);
			std::string text = m_configuration.m_value.m_text->substr(0, m_configuration.m_value.m_length);
			text.resize(m_configuration.m_value.m_length, m_configuration.m_value.m_character_zero);
			m_IPS_240x240.print(text);
		}
		else
		{
			m_IPS_240x240.set_color(m_configuration.m_value.m_color_none);
			for (int i = 0; i < m_configuration.m_value.m_length; ++i)
			{
				m_IPS_240x240.print(m_configuration.m_value.m_character_none);
			}
		}
		m_value_changed = false;
	}
}

void ROBO_DISPLAY_parameter::set_visible(const bool visible)
{
	if (visible != m_configuration.m_visible)
	{
		m_configuration.m_visible = visible;
		m_update = true;
	}
}

void ROBO_DISPLAY_parameter::set_disabled(const bool disabled)
{
	if (disabled != m_configuration.m_disabled)
	{
		m_configuration.m_disabled = disabled;
		m_update = true;
	}
}

void ROBO_DISPLAY_parameter::process_raw()
{
	if (m_configuration.m_visible)
	{
		display_header();
		display_value();
	}
	else
	{
		clear();
	}
	m_update = false;
}
