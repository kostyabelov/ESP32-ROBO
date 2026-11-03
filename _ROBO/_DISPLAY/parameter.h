#pragma once

#include "_ROBO/_DISPLAY/thread.h"
#include "_ROBO/std.h"

class ROBO_DISPLAY_parameter: public ROBO_DISPLAY_thread
{
	public:
		struct __configuration
		{
			struct
			{
				ROBO_IPS_240x240::__type_position _position_X = {0};
				ROBO_IPS_240x240::__type_position _position_Y = {0};
				ROBO_IPS_240x240::__type_font _font = {ROBO_IPS_240x240::_font_6x8};
				uint8_t _font_scale = {2};
				ROBO_IPS_240x240::__type_color _color = {ROBO_IPS_240x240::__color_MAIN};
				int _length = {0};
				char _character_zero = {'\0'};
				std::string _text = {};
			} _header = {};
			struct
			{
				ROBO_IPS_240x240::__type_position _position_X = {-1};
				ROBO_IPS_240x240::__type_position _position_Y = {-1};
				ROBO_IPS_240x240::__type_font _font = {ROBO_IPS_240x240::_font_6x8};
				uint8_t _font_scale = {2};
				ROBO_IPS_240x240::__type_color _color = {ROBO_IPS_240x240::__color_MAIN};
				ROBO_IPS_240x240::__type_color _color_none = {ROBO_IPS_240x240::__color_RED};
				int _length = {0};
				char _character_zero = {'\0'};
				char _character_none = {'-'};
				__type_string_optional _text = {std::nullopt};
			} _value = {};
			bool _visible = {true};
			bool _disabled = {false};
		};
	private:
		static constexpr auto __TAG = "ROBO_DISPLAY_parameter";
		__configuration _configuration;
		bool _header_changed = {true};
		bool _value_changed = {true};
		bool _update = {false};
		void clear();
		void display_header();
		void display_value();
	public:
		inline void set_header(const std::string& header)
		{
			_header_changed |= header != _configuration._header._text;
			_configuration._header._text = header;
		}
		inline void set_header_color(const ROBO_IPS_240x240::__type_color color)
		{
			_header_changed |= color != _configuration._header._color;
			_configuration._header._color = color;
		}
		inline void set_value(const __type_string_optional& value)
		{
			_value_changed |= value != _configuration._value._text;
			_configuration._value._text = value;
		}
		inline void set_value_color(const ROBO_IPS_240x240::__type_color color)
		{
			_value_changed |= color != _configuration._value._color;
			_configuration._value._color = color;
		}
		inline void set_value_color_none(const ROBO_IPS_240x240::__type_color color_none)
		{
			_value_changed |= color_none != _configuration._value._color_none;
			_configuration._value._color_none = color_none;
		}
		void set_visible(const bool visible = {true});
		void set_disabled(const bool disabled = {true});
		esp_err_t initialize() override
		{
			process_raw();
			return ESP_OK;
		}
		void process_raw() override;
		ROBO_DISPLAY_parameter(ROBO_settings& settings, ROBO_IPS_240x240& IPS_240x240, const __configuration& configuration):
			ROBO_DISPLAY_thread(settings, IPS_240x240),
			_configuration(configuration)
		{
			if (-1 == _configuration._value._position_X)
			{
				_configuration._value._position_X = _configuration._header._position_X + ROBO_IPS_240x240::font_width_scaled(_configuration._header._font, _configuration._header._font_scale) * _configuration._header._length;
			}
			if (-1 == _configuration._value._position_Y)
			{
				_configuration._value._position_Y = _configuration._header._position_Y;
			}
		}
};
