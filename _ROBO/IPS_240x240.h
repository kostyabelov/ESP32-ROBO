#pragma once

#include <string>
#include "thread.h"

#define RGBto565(r,g,b) ((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | ((b) >> 3)) 
#define RGBIto565(r,g,b,i) ((((((r)*(i))/255) & 0xF8) << 8) | ((((g)*(i)/255) & 0xFC) << 3) | ((((b)*(i)/255) & 0xFC) >> 3)) 

class ROBO_IPS_240x240: public ROBO_thread
{
	public:
		struct font_style_t
		{
			static constexpr auto WIDTH = 0;
			static constexpr auto HEIGHT_BYTES = 1;
			static constexpr auto START_CHARACTER = 2;
			static constexpr auto END_CHARACTER = 3;
			static constexpr auto DATA = 4;
		};
		using font_t = const uint8_t*;
		using color_t = uint16_t;
		using position_t = int;
		static constexpr auto COLOR_MAIN_LIGHT = RGBto565(255, 255, 255);
		static constexpr auto COLOR_MAIN = RGBto565(208, 208, 208);
		static constexpr auto COLOR_MAIN_DARK = RGBto565(144, 144, 144);
		static constexpr auto COLOR_OFF = RGBto565(144, 144, 144);
		static constexpr auto COLOR_BLACK = 0x0000;
		static constexpr auto COLOR_BLUE = 0x001F;
		static constexpr auto COLOR_RED = 0xF800;
		static constexpr auto COLOR_GREEN = 0x07E0;
		static constexpr auto COLOR_CYAN = 0x07FF;
		static constexpr auto COLOR_MAGENTA = 0xF81F;
		static constexpr auto COLOR_YELLOW = 0xFFE0;
		static constexpr auto COLOR_WHITE = 0xFFFF;
		static const uint8_t FONT_6X8[];
		static const uint8_t FONT_12X16[];
		static const uint8_t FONT_3X8_RSSI[];
		static const uint8_t FONT_6X8_SPECIAL[];
	protected:
		static constexpr auto SCREEN_WIDTH = 240;
		static constexpr auto SCREEN_HEIGHT = 240;
		static constexpr auto MAX_FONT_SCALE = 3;
	private:
		font_t _font = FONT_6X8;
		color_t _color{COLOR_WHITE};
		color_t _striked_out_color{COLOR_RED};
		position_t _position_X{0};
		position_t _position_Y{0};
		uint8_t _font_scale{1};
		bool _striked_out{false};
		uint8_t font_start_character() const
		{
			return *(font() + font_style_t::START_CHARACTER);
		}
		uint8_t font_end_character() const
		{
			return *(font() + font_style_t::END_CHARACTER);
		}
	protected:
		const uint8_t* font_character_offset(const uint8_t character) const
		{
			return character >= font_start_character() && character <= font_end_character() ? font() + font_style_t::DATA + (character - font_start_character()) * font_width() * font_height_bytes() : nullptr;
		}
		inline uint8_t font_scale() const
		{
			return _font_scale;
		}
		inline uint8_t font_width() const
		{
			return font()[font_style_t::WIDTH];
		}
		inline uint8_t font_height() const
		{
			return font_height_bytes() * 8;
		}
		inline uint8_t font_height_bytes() const
		{
			return *(font() + font_style_t::HEIGHT_BYTES);
		}
		inline position_t position_X() const
		{
			return _position_X;
		}
		inline position_t position_Y() const
		{
			return _position_Y;
		}
		virtual void set_next_position() 
		{
			set_position(position_X() + font_width_scaled(), position_Y());
		}
		virtual void draw_character(const char character) = 0;
	public:
		virtual void on() = 0;
		virtual void off() = 0;
		virtual void clear() = 0;
		inline font_t font() const
		{
			return _font;
		}
		inline color_t color() const
		{
			return _color;
		}
		inline bool striked_out() const
		{
			return _striked_out;
		}
		inline color_t striked_out_color() const
		{
			return _striked_out_color;
		}
		inline position_t font_width_scaled() const
		{
			return font_width() * font_scale();
		}
		static position_t font_width_scaled(const font_t font, const uint8_t font_scale)
		{
			return font[font_style_t::WIDTH] * font_scale;
		}
		inline position_t font_height_scaled() const
		{
			return font_height() * font_scale();
		}
		virtual void set_font(const font_t font, const bool striked_out = false)
		{
			_font = font;
			_striked_out = striked_out;
		}
		virtual void set_color(const color_t color)
		{
			_color = color;
		}
		virtual void set_font_scale(const uint8_t font_scale)
		{
			if (font_scale >= 1 && font_scale <= MAX_FONT_SCALE)
			{
				_font_scale = font_scale;
			}
		}
		virtual void set_striked_out_color(const color_t striked_out_color)
		{
			_striked_out_color = striked_out_color;
		}
		virtual void set_position(const position_t position_X = 0, const position_t position_Y = 0)
		{
			_position_X = position_X;
			_position_Y = position_Y;
		}
		virtual void set_rotation(const uint8_t rotation) = 0;
		void print(const char character);
		void print(const char* text);
		void print(const std::string& text);
		ROBO_IPS_240x240(ROBO_settings& settings):
			ROBO_thread(settings)
		{}
};
