#include "parameter.h"

void ROBO_DISPLAY_parameter::clear()
{
	if (update_)
	{
		if (configuration_.header_.length_ > 0)
		{
			IPS_240x240_.set_font(configuration_.header_.font_);
			IPS_240x240_.set_font_scale(configuration_.header_.font_scale_);
			IPS_240x240_.set_position(configuration_.header_.position_X_, configuration_.header_.position_Y_);
			for (int i = 0; i < configuration_.header_.length_; ++i)
			{
				IPS_240x240_.print(configuration_.header_.character_zero_);
			}
		}
		if (configuration_.value_.length_ > 0)
		{
			IPS_240x240_.set_font(configuration_.value_.font_);
			IPS_240x240_.set_font_scale(configuration_.value_.font_scale_);
			IPS_240x240_.set_position(configuration_.value_.position_X_, configuration_.value_.position_Y_);
			for (int i = 0; i < configuration_.value_.length_; ++i)
			{
				IPS_240x240_.print(configuration_.value_.character_zero_);
			}
		}
	}
}

void ROBO_DISPLAY_parameter::display_header()
{
	if (configuration_.header_.length_ == 0)
	{
		header_changed_ = false;
		return;
	}
	if (header_changed_ || update_)
	{
		IPS_240x240_.set_font(configuration_.header_.font_, configuration_.disabled_);
		IPS_240x240_.set_font_scale(configuration_.header_.font_scale_);
		IPS_240x240_.set_position(configuration_.header_.position_X_, configuration_.header_.position_Y_);
		IPS_240x240_.set_color(configuration_.header_.color_);
		std::string text = configuration_.header_.text_.substr(0, configuration_.header_.length_);
		text.resize(configuration_.header_.length_, configuration_.header_.character_zero_);
		IPS_240x240_.print(text);
		header_changed_ = false;
	}
}

void ROBO_DISPLAY_parameter::display_value()
{
	if (configuration_.value_.length_ == 0)
	{
		value_changed_ = false;
		return;
	}
	if (value_changed_ || update_)
	{
		IPS_240x240_.set_font(configuration_.value_.font_, configuration_.disabled_);
		IPS_240x240_.set_font_scale(configuration_.value_.font_scale_);
		IPS_240x240_.set_position(configuration_.value_.position_X_, configuration_.value_.position_Y_);
		if (configuration_.value_.text_)
		{
			IPS_240x240_.set_color(configuration_.value_.color_);
			std::string text = configuration_.value_.text_->substr(0, configuration_.value_.length_);
			text.resize(configuration_.value_.length_, configuration_.value_.character_zero_);
			IPS_240x240_.print(text);
		}
		else
		{
			IPS_240x240_.set_color(configuration_.value_.color_none_);
			for (int i = 0; i < configuration_.value_.length_; ++i)
			{
				IPS_240x240_.print(configuration_.value_.character_none_);
			}
		}
		value_changed_ = false;
	}
}

void ROBO_DISPLAY_parameter::set_visible(const bool visible)
{
	if (visible != configuration_.visible_)
	{
		configuration_.visible_ = visible;
		update_ = true;
	}
}

void ROBO_DISPLAY_parameter::set_disabled(const bool disabled)
{
	if (disabled != configuration_.disabled_)
	{
		configuration_.disabled_ = disabled;
		update_ = true;
	}
}

void ROBO_DISPLAY_parameter::process_raw()
{
	if (configuration_.visible_)
	{
		display_header();
		display_value();
	}
	else
	{
		clear();
	}
	update_ = false;
}
