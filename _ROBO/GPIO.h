#pragma once

#include "driver/gpio.h"

namespace ROBO_GPIO
{
	enum class e_level
	{
		LOW,
		HIGH
	};
	void initialize();
	void attach_ISR(const gpio_num_t GPIO_num, const gpio_int_type_t GPIO_int_type, const gpio_isr_t GPIO_ISR, void* args = nullptr);
	void attach_ISR_POSEDGE(const gpio_num_t GPIO_num, const gpio_isr_t GPIO_ISR);
	void attach_ISR_NEGEDGE(const gpio_num_t GPIO_num, const gpio_isr_t GPIO_ISR);
	void attach_ISR_ANYEDGE(const gpio_num_t GPIO_num, const gpio_isr_t GPIO_ISR);
	void detach_ISR(const gpio_num_t GPIO_num);
	void reset(const gpio_num_t GPIO_num);
	void set(const gpio_num_t GPIO_num, const gpio_mode_t GPIO_mode, const gpio_pullup_t GPIO_pullup, const gpio_pulldown_t GPIO_pulldown);
	void set_input(const gpio_num_t GPIO_num);
	void set_input_pulldown(const gpio_num_t GPIO_num);
	void set_input_pullup(const gpio_num_t GPIO_num);
	void set_output(const gpio_num_t GPIO_num, const e_level level = e_level::LOW);
	e_level get_level(const gpio_num_t GPIO_num);
	void set_level(const gpio_num_t GPIO_num, const e_level level);
	e_level to_level(const bool level);
}
