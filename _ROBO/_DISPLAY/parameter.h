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
				ROBO_IPS_240x240::position_t position_X_{0};
				ROBO_IPS_240x240::position_t position_Y_{0};
				ROBO_IPS_240x240::font_t font_{ROBO_IPS_240x240::FONT_6X8};
				uint8_t font_scale_{2};
				ROBO_IPS_240x240::color_t color_{ROBO_IPS_240x240::COLOR_MAIN};
				int length_{0};
				char character_zero_{'\0'};
				std::string text_{};
			} header_{};
			struct
			{
				ROBO_IPS_240x240::position_t position_X_{-1};
				ROBO_IPS_240x240::position_t position_Y_{-1};
				ROBO_IPS_240x240::font_t font_{ROBO_IPS_240x240::FONT_6X8};
				uint8_t font_scale_{2};
				ROBO_IPS_240x240::color_t color_{ROBO_IPS_240x240::COLOR_MAIN};
				ROBO_IPS_240x240::color_t color_none_{ROBO_IPS_240x240::COLOR_RED};
				int length_{0};
				char character_zero_{'\0'};
				char character_none_{'-'};
				string_optional_t text_{std::nullopt};
			} value_{};
			bool visible_{true};
			bool disabled_{false};
		};
	private:
		static constexpr auto TAG = "ROBO_DISPLAY_parameter";
		__configuration configuration_;
		bool header_changed_{true};
		bool value_changed_{true};
		bool update_{false};
		void clear();
		void display_header();
		void display_value();
	public:
		inline void set_header(const std::string& header)
		{
			header_changed_ |= header != configuration_.header_.text_;
			configuration_.header_.text_ = header;
		}
		inline void set_header_color(const ROBO_IPS_240x240::color_t color)
		{
			header_changed_ |= color != configuration_.header_.color_;
			configuration_.header_.color_ = color;
		}
		inline void set_value(const string_optional_t& value)
		{
			value_changed_ |= value != configuration_.value_.text_;
			configuration_.value_.text_ = value;
		}
		inline void set_value_color(const ROBO_IPS_240x240::color_t color)
		{
			value_changed_ |= color != configuration_.value_.color_;
			configuration_.value_.color_ = color;
		}
		inline void set_value_color_none(const ROBO_IPS_240x240::color_t color_none)
		{
			value_changed_ |= color_none != configuration_.value_.color_none_;
			configuration_.value_.color_none_ = color_none;
		}
		void set_visible(const bool visible = true);
		void set_disabled(const bool disabled = true);
		esp_err_t initialize() override
		{
			process_raw();
			return ESP_OK;
		}
		void process_raw() override;
		ROBO_DISPLAY_parameter(ROBO_settings& settings, ROBO_IPS_240x240& IPS_240x240, const __configuration& configuration):
			ROBO_DISPLAY_thread(settings, IPS_240x240),
			configuration_(configuration)
		{
			if (-1 == configuration_.value_.position_X_)
			{
				configuration_.value_.position_X_ = configuration_.header_.position_X_ + ROBO_IPS_240x240::font_width_scaled(configuration_.header_.font_, configuration_.header_.font_scale_) * configuration_.header_.length_;
			}
			if (-1 == configuration_.value_.position_Y_)
			{
				configuration_.value_.position_Y_ = configuration_.header_.position_Y_;
			}
		}
};
