#include "gptimer.h"

ROBO_gptimer::ROBO_gptimer(const uint32_t resolution_hz, const uint64_t alarm_count, const gptimer_alarm_cb_t gptimer_alarm_cb)
{
	gptimer_config_t gptimer_config{};
	gptimer_config.clk_src = GPTIMER_CLK_SRC_DEFAULT;
	gptimer_config.direction = GPTIMER_COUNT_UP;
	gptimer_config.resolution_hz = resolution_hz;
	ESP_ERROR_CHECK(gptimer_new_timer(&gptimer_config, &_gptimer_handle));
	gptimer_alarm_config_t gptimer_alarm_config{};
	gptimer_alarm_config.reload_count = 0;
	gptimer_alarm_config.alarm_count = alarm_count;
	gptimer_alarm_config.flags.auto_reload_on_alarm = true;
	ESP_ERROR_CHECK(gptimer_set_alarm_action(_gptimer_handle, &gptimer_alarm_config));
	gptimer_event_callbacks_t gptimer_event_callbacks{};
	gptimer_event_callbacks.on_alarm = gptimer_alarm_cb;
	ESP_ERROR_CHECK(gptimer_register_event_callbacks(_gptimer_handle, &gptimer_event_callbacks, nullptr));
	enable();
}

void ROBO_gptimer::disable()
{
	ESP_ERROR_CHECK(gptimer_disable(_gptimer_handle));
}

void ROBO_gptimer::enable()
{
	ESP_ERROR_CHECK(gptimer_enable(_gptimer_handle));
}

void ROBO_gptimer::start()
{
	if (!_active)
	{
		ESP_ERROR_CHECK(gptimer_start(_gptimer_handle));
		_active = true;
	}
}

void ROBO_gptimer::stop()
{
	if (_active)
	{
		ESP_ERROR_CHECK(gptimer_stop(_gptimer_handle));
		_active = false;
	}
}

ROBO_gptimer::~ROBO_gptimer()
{
	stop();
	disable();
	ESP_ERROR_CHECK(gptimer_del_timer(_gptimer_handle));
}
