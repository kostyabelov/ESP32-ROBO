#include "GPIO.h"
#include "esp.h"
#include "esp_attr.h"

namespace ROBO_GPIO
{
	void initialize()
	{
		ROBO_ERROR_CHECK(gpio_install_isr_service(ESP_INTR_FLAG_IRAM));
	}
	void attach_ISR(const gpio_num_t GPIO_num, const gpio_int_type_t GPIO_int_type, const gpio_isr_t GPIO_ISR, void* args)
	{
		ROBO_ERROR_CHECK(gpio_isr_handler_add(GPIO_num, GPIO_ISR, args));
		ROBO_ERROR_CHECK(gpio_set_intr_type(GPIO_num, GPIO_int_type));
		ROBO_ERROR_CHECK(gpio_intr_enable(GPIO_num));
	}
	void attach_ISR_POSEDGE(const gpio_num_t GPIO_num, const gpio_isr_t GPIO_ISR)
	{
		attach_ISR(GPIO_num, GPIO_INTR_POSEDGE, GPIO_ISR);
	}
	void attach_ISR_NEGEDGE(const gpio_num_t GPIO_num, const gpio_isr_t GPIO_ISR)
	{
		attach_ISR(GPIO_num, GPIO_INTR_NEGEDGE, GPIO_ISR);
	}
	void attach_ISR_ANYEDGE(const gpio_num_t GPIO_num, const gpio_isr_t GPIO_ISR)
	{
		attach_ISR(GPIO_num, GPIO_INTR_ANYEDGE, GPIO_ISR);
	}
	void detach_ISR(const gpio_num_t GPIO_num)
	{
		ROBO_ERROR_CHECK(gpio_isr_handler_remove(GPIO_num));
	}
	void reset(const gpio_num_t GPIO_num)
	{
		ROBO_ERROR_CHECK(gpio_reset_pin(GPIO_num));
	}
	void set(const gpio_num_t GPIO_num, const gpio_mode_t GPIO_mode, const gpio_pullup_t GPIO_pullup, const gpio_pulldown_t GPIO_pulldown)
	{
		ROBO_ERROR_CHECK(GPIO_IS_VALID_GPIO(GPIO_num) ? ESP_OK : ESP_ERR_INVALID_ARG);
		gpio_config_t s_gpio_config{};
		s_gpio_config.intr_type = GPIO_INTR_DISABLE;
		s_gpio_config.mode = GPIO_mode;
		s_gpio_config.pin_bit_mask = 1ULL << GPIO_num;
		s_gpio_config.pull_down_en = GPIO_pulldown;
		s_gpio_config.pull_up_en = GPIO_pullup;
		ROBO_ERROR_CHECK(gpio_config(&s_gpio_config));
	}
	void set_input(const gpio_num_t GPIO_num)
	{
		set(GPIO_num, GPIO_MODE_INPUT, GPIO_PULLUP_DISABLE, GPIO_PULLDOWN_DISABLE);
	}
	void set_input_pulldown(const gpio_num_t GPIO_num)
	{
		set(GPIO_num, GPIO_MODE_INPUT, GPIO_PULLUP_DISABLE, GPIO_PULLDOWN_ENABLE);
	}
	void set_input_pullup(const gpio_num_t GPIO_num)
	{
		set(GPIO_num, GPIO_MODE_INPUT, GPIO_PULLUP_ENABLE, GPIO_PULLDOWN_DISABLE);
	}
	void set_output(const gpio_num_t GPIO_num, const e_level level)
	{
		set(GPIO_num, GPIO_MODE_OUTPUT, GPIO_PULLUP_DISABLE, GPIO_PULLDOWN_DISABLE);
		set_level(GPIO_num, level);
	}
	e_level IRAM_ATTR get_level(const gpio_num_t GPIO_num)
	{
		ESP_ERROR_CHECK(GPIO_IS_VALID_GPIO(GPIO_num) ? ESP_OK : ESP_ERR_INVALID_ARG);
		return gpio_get_level(GPIO_num) == 0 ? e_level::LOW : e_level::HIGH;
	}
	void IRAM_ATTR set_level(const gpio_num_t GPIO_num, const e_level level)
	{
		ESP_ERROR_CHECK(gpio_set_level(GPIO_num, level == e_level::LOW ? 0 : 1));
	}
	e_level to_level(const bool level)
	{
		return level ? e_level::HIGH : e_level::LOW;
	}
}
