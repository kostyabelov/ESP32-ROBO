#include <esp_task_wdt.h>
#include <cmath>
#include <esp_heap_caps.h>
#include <esp_system.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "_ROBO/GPIO.h"
#include "_ROBO/I2C.h"
#include <esp_log.h>
#include <format>
#include "_ROBO/esp.h"
#include "_ROBO/debug.h"
#include "_ROBO/SPIFFS.h"
#include "_ROBO/NVS.h"
#include "_ROBO/NVS_SPIFFS.h"
#include "_ROBO/IPS_240x240_I2C.h"
#include "_ROBO/DS3231.h"
#include "_ROBO/date_time.h"
#include "_ROBO/SIM800L.h"
#include "_ROBO/WIFI.h"
#include "_ROBO/SNTP_protocol.h"
#include "_ROBO/SNTP.h"
#include "_ROBO/AHT21.h"
#include "_ROBO/BMP280.h"
#include "_ROBO/beeper.h"
#include "_ROBO/_DISPLAY/WIFI.h"
#include "_ROBO/_DISPLAY/MQTT.h"
#include "_ROBO/_DISPLAY/SNTP.h"
#include "_ROBO/_DISPLAY/date_time.h"
#include "_ROBO/_DISPLAY/GSM.h"
#include "_ROBO/_DISPLAY/parameter.h"
#include "_ROBO/_HOME/_CONTROL/globals.h"
#include "_ROBO/_HOME/_CONTROL/control.h"
#include "_ROBO/_HOME/_CONTROL/settings.h"
#include "_ROBO/_HOME/_CONTROL/CLI.h"
#include "_ROBO/_HOME/_CONTROL/power_control.h"
#include "_ROBO/_HOME/_CONTROL/_DISPLAY/power.h"
#include "_ROBO/_HOME/_CONTROL/_MQTT/processor.h"

const char* __firmware_version = "2.2.0";

static constexpr auto __TAG = "CONTROL";
static constexpr auto __ESP_LOG_off = false;
static constexpr auto __ESP_LOG_GPIO_off = true;
static constexpr auto __DEBUG_display_range = false;
static constexpr auto __app_main_delay_millis = 0;
#if CONFIG_IDF_TARGET_ESP32S2
static constexpr auto __reset_gpio_num = GPIO_NUM_21;
static constexpr auto __beeper_gpio_num = GPIO_NUM_35;
static constexpr auto __SIM800L_RST_gpio_num = GPIO_NUM_18;
static constexpr auto __SIM800L_UART_num = UART_NUM_0;
static constexpr auto __SIM800L_TX_gpio_num = GPIO_NUM_16;
static constexpr auto __SIM800L_RX_gpio_num = GPIO_NUM_33;
static constexpr auto __I2C_SDA_gpio_num = GPIO_NUM_37;
static constexpr auto __I2C_SCL_gpio_num = GPIO_NUM_39;
#else
static constexpr auto __reset_gpio_num = GPIO_NUM_21;
static constexpr auto __beeper_gpio_num = GPIO_NUM_36;
static constexpr auto __SIM800L_RST_gpio_num = GPIO_NUM_18;
static constexpr auto __SIM800L_UART_num = UART_NUM_0;
static constexpr auto __SIM800L_TX_gpio_num = GPIO_NUM_16;
static constexpr auto __SIM800L_RX_gpio_num = GPIO_NUM_35;
static constexpr auto __I2C_SDA_gpio_num = GPIO_NUM_44;
static constexpr auto __I2C_SCL_gpio_num = GPIO_NUM_43;
#endif
static constexpr auto __sensors_update_interval_millis = 10000;
static constexpr auto __timer_1_second_interval_seconds = 1;
static constexpr auto __voltage_measures_minimal = 10;
static constexpr ROBO_beeper::__sequence::__signal __test_signals[]{{100, 100}, {200, 100}, {300, 1000}};
static constexpr ROBO_beeper::__sequence __test_sequence{3, __test_signals};
static constexpr ROBO_beeper::__sequence::__signal __L_up_signals[]{{100, 100}, {100, 100}, {100, 500}};
static constexpr ROBO_beeper::__sequence __L_up_sequence{3, __L_up_signals};
static constexpr ROBO_beeper::__sequence::__signal __L_up_partial_signals[]{{700, 100}, {100, 100}};
static constexpr ROBO_beeper::__sequence __L_up_partial_sequence{2, __L_up_partial_signals};
static constexpr ROBO_beeper::__sequence::__signal __L_down_signals[]{{700, 300}};
static constexpr ROBO_beeper::__sequence __L_down_sequence{1, __L_down_signals};
// TODO
static constexpr auto __beeper_change_connection_interval_seconds = 60;
static constexpr auto __beeper_repeats_short = 3;
static constexpr auto __beeper_repeats_long = 10;

// BASE
static ROBO_NVS_SPIFFS _BASE_NVS;
static CONTROL_settings _BASE_settings(_BASE_NVS);

// SYSTEM
static ROBO_IPS_240x240_I2C _IPS_240x240(_BASE_settings);
static ROBO_DS3231 _SYSTEM_DS3231(_BASE_settings);
static ROBO_AHT21 _SYSTEM_AHT21(_BASE_settings);
static ROBO_BMP280 _SYSTEM_BMP280(_BASE_settings);
static ROBO_SIM800L _SYSTEM_SIM800L(_BASE_settings, __SIM800L_UART_num, __SIM800L_TX_gpio_num, __SIM800L_RX_gpio_num, __SIM800L_RST_gpio_num);
static ROBO_beeper _SYSTEM_beeper(_BASE_settings, __beeper_gpio_num);
static ROBO_WIFI _SYSTEM_WIFI(_BASE_settings);
static ROBO_SNTP_protocol _SYSTEM_SNTP_protocol(_BASE_settings);
static ROBO_SNTP _SYSTEM_SNTP(_BASE_settings, _SYSTEM_SNTP_protocol);
static CONTROL_power_control _SYSTEM_power_control(_BASE_settings);
static CONTROL _SYSTEM_control(_SYSTEM_AHT21, _SYSTEM_BMP280, _SYSTEM_SIM800L, _BASE_settings, _SYSTEM_power_control);
static CONTROL_MQTT_topics _SYSTEM_MQTT_topics;
static CONTROL_MQTT_processor _SYSTEM_MQTT_processor(_BASE_settings, _SYSTEM_MQTT_topics, _SYSTEM_control);
static CONTROL_CLI _SYSTEM_CLI(_BASE_settings, _SYSTEM_control);
static ROBO_base_thread _SYSTEM_timer_1_second;

// DISPLAY
namespace __DISPLAY
{
	struct __V
	{
		static constexpr auto very_low = 180;
		static constexpr auto low = 200;
		static constexpr auto high = 240;
		static constexpr auto very_high = 260;
		static constexpr auto RGB = 200;
		static constexpr auto color_very_low_voltage = RGBto565(RGB, 0, 0);
		static constexpr auto color_low_voltage = RGBto565(RGB, RGB, 0);
		static constexpr auto color_normal_voltage = RGBto565(0, RGB, 0);
		static constexpr auto color_high_voltage = RGBto565(RGB, RGB, 0);
		static constexpr auto color_very_high_voltage = RGBto565(RGB, 0, 0);
	};
}

static ROBO_DISPLAY_WIFI _DISPLAY_WIFI(_BASE_settings, _IPS_240x240);
static ROBO_DISPLAY_MQTT _DISPLAY_MQTT(_BASE_settings, _IPS_240x240, _SYSTEM_MQTT_processor);
static ROBO_DISPLAY_SNTP _DISPLAY_SNTP(_BASE_settings, _IPS_240x240, _SYSTEM_SNTP);
static ROBO_DISPLAY_date_time _DISPLAY_date_time(_BASE_settings, _IPS_240x240);
static ROBO_DISPLAY_GSM _DISPLAY_GSM(_BASE_settings, _IPS_240x240, _SYSTEM_SIM800L);
static ROBO_DISPLAY_parameter _DISPLAY_Ti(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 156,
			._position_Y = 64,
			._color = ROBO_IPS_240x240::__color_MAIN_DARK,
			._length = 2,
			._text = "T "
		},
		._value
		{
			._color = ROBO_IPS_240x240::__color_MAIN_DARK,
			._length = 5
		}
	}
);
static ROBO_DISPLAY_parameter _DISPLAY_Hi(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 156,
			._position_Y = 80,
			._color = ROBO_IPS_240x240::__color_MAIN_DARK,
			._length = 2,
			._text = "H "
		},
		._value
		{
			._color = ROBO_IPS_240x240::__color_MAIN_DARK,
			._length = 5
		}
	}
);
static ROBO_DISPLAY_parameter _DISPLAY_To(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 156,
			._position_Y = 32,
			._color = ROBO_IPS_240x240::__color_MAIN_LIGHT,
			._length = 2,
			._text = "T "
		},
		._value
		{
			._color = ROBO_IPS_240x240::__color_MAIN_LIGHT,
			._length = 5
		}
	}
);
static ROBO_DISPLAY_parameter _DISPLAY_Ho(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 156,
			._position_Y = 48,
			._color = ROBO_IPS_240x240::__color_MAIN_LIGHT,
			._length = 2,
			._text = "H "
		},
		._value
		{
			._color = ROBO_IPS_240x240::__color_MAIN_LIGHT,
			._length = 5
		}
	}
);
static ROBO_DISPLAY_parameter _DISPLAY_P(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 156,
			._position_Y = 96,
			._color = ROBO_IPS_240x240::__color_MAIN_DARK,
			._length = 2,
			._text = "P "
		},
		._value
		{
			._color = ROBO_IPS_240x240::__color_MAIN_DARK,
			._length = 5
		}
	}
);
static ROBO_DISPLAY_parameter _DISPLAY_header_L(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 18,
			._position_Y = 120,
			._font_scale = 3,
			._length = 1,
			._text = "L"
		}
	}
);
static ROBO_DISPLAY_parameter _DISPLAY_header_S_L(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 57,
			._position_Y = 124,
			._font_scale = 2,
			._color = ROBO_IPS_240x240::__color_MAIN,
			._length = 3,
			._text = "<<<"
		},
		._visible = false
	}
);
static ROBO_DISPLAY_parameter _DISPLAY_header_S(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 93,
			._position_Y = 120,
			._font_scale = 3,
			._color = HOME::__DISPLAY::S_connection::colors::unknown,
			._length = 3,
			._text = HOME::__DISPLAY::S_connection::headers::unknown
		}
	}
);
static ROBO_DISPLAY_parameter _DISPLAY_header_S_G(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 147,
			._position_Y = 124,
			._font_scale = 2,
			._color = ROBO_IPS_240x240::__color_MAIN,
			._length = 3,
			._text = ">>>"
		},
		._visible = false
	}
);
static ROBO_DISPLAY_parameter _DISPLAY_header_G(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 204,
			._position_Y = 120,
			._font_scale = 3,
			._length = 1,
			._text = "G"
		}
	}
);
static ROBO_DISPLAY_parameter _DISPLAY_L1(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 0,
			._position_Y = 152
		},
		._value
		{
			._font_scale = 3,
			._length = 3
		}
	}
);
static ROBO_DISPLAY_parameter _DISPLAY_L2(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 0,
			._position_Y = 184
		},
		._value
		{
			._font_scale = 3,
			._length = 3
		}
	}
);
static ROBO_DISPLAY_parameter _DISPLAY_L3(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 0,
			._position_Y = 216
		},
		._value
		{
			._font_scale = 3,
			._length = 3
		}
	}
);
static ROBO_DISPLAY_parameter _DISPLAY_G(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 186,
			._position_Y = 152
		},
		._value
		{
			._font_scale = 3,
			._length = 3
		}
	}
);
static ROBO_DISPLAY_parameter _DISPLAY_S1(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 93,
			._position_Y = 152
		},
		._value
		{
			._font_scale = 3,
			._color = ROBO_IPS_240x240::__color_MAIN_DARK,
			._length = 3
		}
	}
);
static ROBO_DISPLAY_parameter _DISPLAY_S2(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 93,
			._position_Y = 184
		},
		._value
		{
			._font_scale = 3,
			._color = ROBO_IPS_240x240::__color_MAIN_DARK,
			._length = 3
		}
	}
);
static ROBO_DISPLAY_parameter _DISPLAY_S3(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 93,
			._position_Y = 216
		},
		._value
		{
			._font_scale = 3,
			._color = ROBO_IPS_240x240::__color_MAIN_DARK,
			._length = 3
		}
	}
);

static constexpr auto __auxilary_task_name = "auxilary";
static constexpr auto __auxilary_stack_size = 2048;
TaskHandle_t _auxilary_task_handle{};
StackType_t* _auxilary_stack{};
StaticTask_t _auxilary_static_task{};

void auxilary(void* args)
{
	while (true)
	{
		CONTROL_voltage_measure::process();
		_SYSTEM_beeper.process();
	}
}

extern "C" void app_main()
{
	// BASE
	ROBO_GPIO::initialize();
	ROBO_GPIO::set_input_pullup(__reset_gpio_num);
	ROBO_NVS::initialize();
	ROBO_SPIFFS::mount();
	ESP_ERROR_CHECK(ROBO_I2C::initialize(__I2C_SDA_gpio_num, __I2C_SCL_gpio_num));
	ESP_ERROR_CHECK(_BASE_NVS.initialize());
	_BASE_settings.set_RESET(ROBO_GPIO::get_level(__reset_gpio_num) == ROBO_GPIO::__level::LOW);
	ESP_ERROR_CHECK(_BASE_settings.initialize());
	ROBO_flags::settings_changed.set();
	ROBO_date_time::TZ_set(_BASE_settings.TZ());
	ROBO_date_time::set();

	// SYSTEM
	int _voltage_measures = 0;
	__type_ROBO_timer_optional _last_change_connection_seconds = std::nullopt;
	if (const esp_err_t err = _SYSTEM_DS3231.initialize(); err != ESP_OK)
	{
		ESP_LOGW(__TAG, "DS3231 init failed: %s", esp_err_to_name(err));
	}
	_SYSTEM_AHT21.initialize();
	_SYSTEM_AHT21.set_interval_millis(__sensors_update_interval_millis);
	_SYSTEM_BMP280.initialize();
	_SYSTEM_BMP280.set_interval_millis(__sensors_update_interval_millis);
	_SYSTEM_SIM800L.initialize();
	_SYSTEM_beeper.initialize();
	_SYSTEM_beeper.set_frequency(_BASE_settings.beeper_frequency());
	_SYSTEM_beeper.set_disabled(_BASE_settings.beeper_disabled());
	_SYSTEM_WIFI.initialize();
	_SYSTEM_SNTP.initialize();
	_SYSTEM_power_control.initialize();
	_SYSTEM_MQTT_topics.set_SITE_UNIT(_BASE_settings.MQTT_site(), _BASE_settings.MQTT_unit());
	ESP_ERROR_CHECK(_SYSTEM_MQTT_processor.initialize());
	_SYSTEM_CLI.initialize();
	_SYSTEM_timer_1_second.set_interval_seconds(__timer_1_second_interval_seconds);
	_SYSTEM_timer_1_second.set_as_timer();

	// AUXILARY
	ESP_ERROR_CHECK(CONTROL_voltage_measure::initialize());
	_auxilary_stack = static_cast<StackType_t*>(heap_caps_malloc_prefer(__auxilary_stack_size * sizeof(StackType_t), 2, MALLOC_CAP_DEFAULT | MALLOC_CAP_SPIRAM, MALLOC_CAP_DEFAULT | MALLOC_CAP_INTERNAL));
	ESP_ERROR_CHECK(_auxilary_stack != nullptr ? ESP_OK : ESP_ERR_NO_MEM);
#if CONFIG_IDF_TARGET_ESP32S2
	_auxilary_task_handle = xTaskCreateStatic(auxilary, __auxilary_task_name, __auxilary_stack_size, NULL, uxTaskPriorityGet(NULL), _auxilary_stack, &_auxilary_static_task);
#else
	_auxilary_task_handle = xTaskCreateStaticPinnedToCore(auxilary, __auxilary_task_name, __auxilary_stack_size, NULL, uxTaskPriorityGet(NULL), _auxilary_stack, &_auxilary_static_task, 1);
#endif
	ESP_ERROR_CHECK(_auxilary_task_handle != nullptr ? ESP_OK : ESP_FAIL);

	// DISPLAY
	if (const esp_err_t err = _IPS_240x240.initialize(); err != ESP_OK)
	{
		ESP_LOGW(__TAG, "IPS_240x240 init failed: %s", esp_err_to_name(err));
	}
	_IPS_240x240.set_striked_out_color(ROBO_IPS_240x240::__color_RED);
	_DISPLAY_WIFI.initialize();
	_DISPLAY_GSM.initialize();
	_DISPLAY_MQTT.initialize();
	_DISPLAY_SNTP.initialize();
	_DISPLAY_date_time.initialize();
	_IPS_240x240.set_mode(_BASE_settings.display_mode());
	_IPS_240x240.set_detect_range(_BASE_settings.display_detect_range());
	_IPS_240x240.set_delay(_BASE_settings.display_delay());

	// LOG
	if (__ESP_LOG_GPIO_off)
	{
		esp_log_level_set("gpio", ESP_LOG_NONE);
	}
	if (__ESP_LOG_off)
	{
		esp_log_level_set("*", ESP_LOG_NONE);
	}

	// SMS
	/*
	ROBO_SIM800L::__command _command_SMS;
	_SYSTEM_SIM800L.push_SMS(_command_SMS, "+79165080307", "TEST");
	*/

	// MAIN LOOP
	for (;;)
	{
		// BASE
		if (_BASE_settings.idle())
		{
			if (ROBO_flags::settings_changed.is_set_reset())
			{
				_BASE_settings.write();
			}
		}
		_BASE_settings.process();
		ROBO_date_time::set();

		// SYSTEM
		_SYSTEM_DS3231.process();
		_SYSTEM_AHT21.process();
		_SYSTEM_BMP280.process();
		_SYSTEM_SIM800L.process();
		_SYSTEM_WIFI.process();
		_SYSTEM_SNTP.process();
		_SYSTEM_power_control.process();
		_SYSTEM_MQTT_processor.process();
		_SYSTEM_CLI.process();
		_SYSTEM_timer_1_second.process();

		// ACTIONS
		if (CONTROL_CLI::__actions::beeper_test.is_set_reset())
		{
			_SYSTEM_beeper.set_sequence(&__test_sequence, __beeper_repeats_short);
		}

		// FIELDS
		if (HOME_settings::__fields::display_mode.is_set_reset())
		{
			_IPS_240x240.set_mode(_BASE_settings.display_mode());
			HOME_MQTT_processor::__publish::display_mode.set();
		}
		if (HOME_settings::__fields::display_detect_range.is_set_reset())
		{
			_IPS_240x240.set_detect_range(_BASE_settings.display_detect_range());
		}
		if (HOME_settings::__fields::display_delay.is_set_reset())
		{
			_IPS_240x240.set_delay(_BASE_settings.display_delay());
		}
		if (CONTROL_settings::__fields::beeper_frequency.is_set_reset())
		{
			_SYSTEM_beeper.set_frequency(_BASE_settings.beeper_frequency());
		}
		if (CONTROL_settings::__fields::beeper_disabled.is_set_reset())
		{
			_SYSTEM_beeper.set_disabled(_BASE_settings.beeper_disabled());
		}

		// EVENTS
		if (_SYSTEM_timer_1_second.ready())
		{
			CONTROL_MQTT_processor::__publish::S_connection.set();
			if (__voltage_measures_minimal == _voltage_measures)
			{
				CONTROL_MQTT_processor::__publish::voltage.set();
			}
			auto V_color = [](int V)
			{
				if (V < __DISPLAY::__V::very_low)
				{
					return __DISPLAY::__V::color_very_low_voltage;
				}
				if (V < __DISPLAY::__V::low)
				{
					return __DISPLAY::__V::color_low_voltage;
				}
				if (V > __DISPLAY::__V::very_high)
				{
					return __DISPLAY::__V::color_very_high_voltage;
				}
				if (V > __DISPLAY::__V::high)
				{
					return __DISPLAY::__V::color_high_voltage;
				}
				return __DISPLAY::__V::color_normal_voltage;
			};
			int V{};
			// L1
			V = _SYSTEM_control.voltage(CONTROL::__ADC_channels::L1);
			_DISPLAY_L1.set_value_color(V_color(V));
			_DISPLAY_L1.set_value(V ? __type_string_optional(std::format("{:3d}", V)) : std::nullopt);
			// L2
			V = _SYSTEM_control.voltage(CONTROL::__ADC_channels::L2);
			_DISPLAY_L2.set_value_color(V_color(V));
			_DISPLAY_L2.set_value(V ? __type_string_optional(std::format("{:3d}", V)) : std::nullopt);
			// L3
			V = _SYSTEM_control.voltage(CONTROL::__ADC_channels::L3);
			_DISPLAY_L3.set_value_color(V_color(V));
			_DISPLAY_L3.set_value(V ? __type_string_optional(std::format("{:3d}", V)) : std::nullopt);
			// G
			V = _SYSTEM_control.voltage(CONTROL::__ADC_channels::G);
			_DISPLAY_G.set_value_color(V_color(V));
			_DISPLAY_G.set_value(V ? __type_string_optional(std::format("{:3d}", V)) : std::nullopt);
			// S1
			V = _SYSTEM_control.voltage(CONTROL::__ADC_channels::S1);
			_DISPLAY_S1.set_value(V ? __type_string_optional(std::format("{:3d}", V)) : std::nullopt);
			// S2
			V = _SYSTEM_control.voltage(CONTROL::__ADC_channels::S2);
			_DISPLAY_S2.set_value(V ? __type_string_optional(std::format("{:3d}", V)) : std::nullopt);
			// S3
			V = _SYSTEM_control.voltage(CONTROL::__ADC_channels::S3);
			_DISPLAY_S3.set_value(V ? __type_string_optional(std::format("{:3d}", V)) : std::nullopt);
		}
		if (ROBO_SNTP::__flags::time_updated.is_set_reset())
		{
			if (const esp_err_t err = _SYSTEM_DS3231.update(); err != ESP_OK)
			{
				ESP_LOGW(__TAG, "DS3231 update failed: %s", esp_err_to_name(err));
			}
		}
		if (_SYSTEM_AHT21.ready())
		{
			__type_float_optional Ti = _SYSTEM_AHT21.temperature();
			_DISPLAY_Ti.set_value(Ti ? __type_string_optional(std::string(Ti < 0.0 ? "-" : (0.0 == Ti) ? " " : "+") + std::format("{:4.1f}", abs(*Ti))) : std::nullopt);
			HOME_MQTT_processor::__publish::temperature.set();
			__type_float_optional Hi = _SYSTEM_AHT21.humidity();
			_DISPLAY_Hi.set_value(Hi ? __type_string_optional(std::format("{:5.1f}", abs(*Hi))) : std::nullopt);
			HOME_MQTT_processor::__publish::humidity.set();
		}
		__type_float_optional To = _SYSTEM_MQTT_processor.WST_temperature();
		_DISPLAY_To.set_value(To ? __type_string_optional(std::string(To < 0.0 ? "-" : (0.0 == To) ? " " : "+") + std::format("{:4.1f}", abs(*To))) : std::nullopt);
		__type_float_optional Ho = _SYSTEM_MQTT_processor.WST_humidity();
		_DISPLAY_Ho.set_value(Ho ? __type_string_optional(std::format("{:5.1f}", abs(*Ho))) : std::nullopt);
		if (_SYSTEM_BMP280.ready())
		{
			__type_float_optional P = _SYSTEM_BMP280.pressure_mmHg();
			_DISPLAY_P.set_value(P ? __type_string_optional(std::format("{:5.1f}", abs(*P))) : std::nullopt);
			HOME_MQTT_processor::__publish::pressure.set();
		}
		if (_SYSTEM_power_control.ready())
		{
			if (_voltage_measures < __voltage_measures_minimal)
			{
				++_voltage_measures;
			}
			else
			{
				_SYSTEM_control.set_measure_results();
			}
		}
		if (_SYSTEM_control.L_state_changed())
		{
			switch (_SYSTEM_control.L_state())
			{
				case CONTROL::__L_states::power_on:
					{
						break;
					}
				case CONTROL::__L_states::up_1_2_3:
					{
						if (CONTROL::__L_states::power_on == _SYSTEM_control.L_state_previous())
						{
							_SYSTEM_beeper.set_sequence(&__L_up_sequence, __beeper_repeats_short);
						}
						else
						{
							_SYSTEM_beeper.set_sequence(&__L_up_sequence, __beeper_repeats_long);
						}
						break;
					}
				case CONTROL::__L_states::up_1:
				case CONTROL::__L_states::up_2:
				case CONTROL::__L_states::up_3:
				case CONTROL::__L_states::up_1_2:
				case CONTROL::__L_states::up_1_3:
				case CONTROL::__L_states::up_2_3:
					{
						if (CONTROL::__L_states::power_on == _SYSTEM_control.L_state_previous())
						{
							_SYSTEM_beeper.set_sequence(&__L_up_partial_sequence, __beeper_repeats_short);
						}
						else
						{
							_SYSTEM_beeper.set_sequence(&__L_up_partial_sequence, __beeper_repeats_long);
						}
						break;
					}
				case CONTROL::__L_states::down:
					{
						if (CONTROL::__L_states::power_on == _SYSTEM_control.L_state_previous())
						{
							_SYSTEM_beeper.set_sequence(&__L_down_sequence, __beeper_repeats_short);
						}
						else
						{
							_SYSTEM_beeper.set_sequence(&__L_down_sequence, __beeper_repeats_long);
						}
						break;
					}
			}
		}
		switch (_SYSTEM_control.L_state())
		{
				case CONTROL::__L_states::up_1:
				case CONTROL::__L_states::up_2:
				case CONTROL::__L_states::up_3:
				case CONTROL::__L_states::up_1_2:
				case CONTROL::__L_states::up_1_3:
				case CONTROL::__L_states::up_2_3:
				case CONTROL::__L_states::up_1_2_3:
					{
						if (_SYSTEM_control.S_connection() != CONTROL::__S_connection::line)
						{
							if (std::nullopt == _last_change_connection_seconds)
							{
								_last_change_connection_seconds = ROBO_timer::seconds();
							}
							else
							{
								if (ROBO_timer::exceeded(ROBO_timer::seconds(), *_last_change_connection_seconds, __beeper_change_connection_interval_seconds))
								{
									_last_change_connection_seconds = ROBO_timer::seconds();
									_SYSTEM_beeper.set_sequence(&__L_up_sequence, __beeper_repeats_long);
								}
							}
						}
						else
						{
							_last_change_connection_seconds = std::nullopt;
						}
						break;
					}
				case CONTROL::__L_states::power_on:
				case CONTROL::__L_states::down:
					{
						_last_change_connection_seconds = std::nullopt;
						break;
					}
		}
		switch (_SYSTEM_control.S_connection())
		{
			case CONTROL::__S_connection::unknown:
				{
					_DISPLAY_header_S.set_header_color(HOME::__DISPLAY::S_connection::colors::unknown);
					_DISPLAY_header_S.set_header(HOME::__DISPLAY::S_connection::headers::unknown);
					_DISPLAY_header_S_L.set_visible(false);
					_DISPLAY_header_S_G.set_visible(false);
					break;
				}
			case CONTROL::__S_connection::line:
				{
					_DISPLAY_header_S.set_header_color(HOME::__DISPLAY::S_connection::colors::line);
					_DISPLAY_header_S.set_header(HOME::__DISPLAY::S_connection::headers::line);
					_DISPLAY_header_S_L.set_visible();
					_DISPLAY_header_S_G.set_visible(false);
					break;
				}
			case CONTROL::__S_connection::generator:
				{
					_DISPLAY_header_S.set_header_color(HOME::__DISPLAY::S_connection::colors::generator);
					_DISPLAY_header_S.set_header(HOME::__DISPLAY::S_connection::headers::generator);
					_DISPLAY_header_S_L.set_visible(false);
					_DISPLAY_header_S_G.set_visible();
					break;
				}
		}
		if (ROBO_flags::restart.is_set_reset())
		{
			esp_restart();
		}

		// DISPLAY
		_IPS_240x240.process();
		_DISPLAY_WIFI.process();
		_DISPLAY_GSM.process();
		_DISPLAY_MQTT.process();
		_DISPLAY_SNTP.process();
		_DISPLAY_date_time.process();
		_DISPLAY_Ti.process();
		_DISPLAY_Hi.process();
		_DISPLAY_To.process();
		_DISPLAY_Ho.process();
		_DISPLAY_P.process();
		_DISPLAY_header_L.process();
		_DISPLAY_header_G.process();
		_DISPLAY_header_S_L.process();
		_DISPLAY_header_S.process();
		_DISPLAY_header_S_G.process();
		_DISPLAY_L1.process();
		_DISPLAY_L2.process();
		_DISPLAY_L3.process();
		_DISPLAY_G.process();
		_DISPLAY_S1.process();
		_DISPLAY_S2.process();
		_DISPLAY_S3.process();

		// DUBUG #0: display range
		if (__DEBUG_display_range && _IPS_240x240.range_changed())
		{
			ROBO_debug::set(0, std::to_string(_IPS_240x240.range()));
		}

		// DEBUG: loop micros
		ROBO_debug::set_loop_micros();

		// DELAY
		if (__app_main_delay_millis)
		{
			vTaskDelay(pdMS_TO_TICKS(__app_main_delay_millis));
		}
		else
		{
			esp_task_wdt_reset();
		}
	}
}
