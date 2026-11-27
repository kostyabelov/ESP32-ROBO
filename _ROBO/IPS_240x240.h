#pragma once

#include <string>
#include "thread.h"

#define RGBto565(r,g,b) ((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | ((b) >> 3)) 
#define RGBIto565(r,g,b,i) ((((((r)*(i))/255) & 0xF8) << 8) | ((((g)*(i)/255) & 0xFC) << 3) | ((((b)*(i)/255) & 0xFC) >> 3)) 

class ROBO_IPS_240x240: public ROBO_thread
{
	public:
		struct __font
		{
			static constexpr auto width = 0;
			static constexpr auto height_bytes = 1;
			static constexpr auto start_character = 2;
			static constexpr auto end_character = 3;
			static constexpr auto data = 4;
		};
		typedef const uint8_t* __type_font;
		typedef uint16_t __type_color;
		typedef int __type_position;
		static constexpr auto __color_MAIN_LIGHT = RGBto565(255, 255, 255);
		static constexpr auto __color_MAIN = RGBto565(208, 208, 208);
		static constexpr auto __color_MAIN_DARK = RGBto565(144, 144, 144);
		static constexpr auto __color_OFF = RGBto565(144, 144, 144);
		static constexpr auto __color_BLACK = 0x0000;
		static constexpr auto __color_BLUE = 0x001F;
		static constexpr auto __color_RED = 0xF800;
		static constexpr auto __color_GREEN = 0x07E0;
		static constexpr auto __color_CYAN = 0x07FF;
		static constexpr auto __color_MAGENTA = 0xF81F;
		static constexpr auto __color_YELLOW = 0xFFE0;
		static constexpr auto __color_WHITE = 0xFFFF;
		static const uint8_t _font_6x8[];
		static const uint8_t _font_12x16[];
		static const uint8_t _font_3x8_RSSI[];
		static const uint8_t _font_6x8_special[];
	protected:
		static constexpr auto __screen_width = 240;
		static constexpr auto __screen_height = 240;
		static constexpr auto __max_font_scale = 3;
	private:
		__type_font _font = _font_6x8;
		__type_color _color{__color_WHITE};
		__type_color _striked_out_color{__color_RED};
		__type_position _position_X{0};
		__type_position _position_Y{0};
		uint8_t _font_scale{1};
		bool _striked_out{false};
		uint8_t font_start_character() const
		{
			return *(font() + __font::start_character);
		}
		uint8_t font_end_character() const
		{
			return *(font() + __font::end_character);
		}
	protected:
		const uint8_t* font_character_offset(const uint8_t character) const
		{
			return character >= font_start_character() && character <= font_end_character() ? font() + __font::data + (character - font_start_character()) * font_width() * font_height_bytes() : nullptr;
		}
		inline uint8_t font_scale() const
		{
			return _font_scale;
		}
		inline uint8_t font_width() const
		{
			return font()[__font::width];
		}
		inline uint8_t font_height() const
		{
			return font_height_bytes() * 8;
		}
		inline uint8_t font_height_bytes() const
		{
			return *(font() + __font::height_bytes);
		}
		inline __type_position position_X() const
		{
			return _position_X;
		}
		inline __type_position position_Y() const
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
		inline __type_font font() const
		{
			return _font;
		}
		inline __type_color color() const
		{
			return _color;
		}
		inline bool striked_out() const
		{
			return _striked_out;
		}
		inline __type_color striked_out_color() const
		{
			return _striked_out_color;
		}
		inline __type_position font_width_scaled() const
		{
			return font_width() * font_scale();
		}
		static __type_position font_width_scaled(const __type_font font, const uint8_t font_scale)
		{
			return font[__font::width] * font_scale;
		}
		inline __type_position font_height_scaled() const
		{
			return font_height() * font_scale();
		}
		virtual void set_font(const __type_font font, const bool striked_out = false)
		{
			_font = font;
			_striked_out = striked_out;
		}
		virtual void set_color(const __type_color color)
		{
			_color = color;
		}
		virtual void set_font_scale(const uint8_t font_scale)
		{
			if (font_scale >= 1 && font_scale <= __max_font_scale)
			{
				_font_scale = font_scale;
			}
		}
		virtual void set_striked_out_color(const __type_color striked_out_color)
		{
			_striked_out_color = striked_out_color;
		}
		virtual void set_position(const __type_position position_X = 0, const __type_position position_Y = 0)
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
