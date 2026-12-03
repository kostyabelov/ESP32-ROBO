#include <format>
#include <cmath>
#include <esp_system.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "_ROBO/NVS.h"
#include "_ROBO/I2C.h"
#include <esp_task_wdt.h>
#include <esp_log.h>
#include "_ROBO/GPIO.h"
#include "_ROBO/debug.h"
#include "_ROBO/flags.h"
#include "_ROBO/esp.h"
#include "_ROBO/SPIFFS.h"
#include "_ROBO/NVS_SPIFFS.h"
#include "_ROBO/IPS_240x240_I2C.h"
#include "_ROBO/DS3231.h"
#include "_ROBO/date_time.h"
#include "_ROBO/WIFI.h"
#include "_ROBO/SNTP_protocol.h"
#include "_ROBO/SNTP.h"
#include "_ROBO/AHT21.h"
#include "_ROBO/BMP280.h"
#include "_ROBO/IR_NEC.h"
#include "_ROBO/gptimer.h"
#include "_ROBO/_DISPLAY/WIFI.h"
#include "_ROBO/_DISPLAY/MQTT.h"
#include "_ROBO/_DISPLAY/SNTP.h"
#include "_ROBO/_DISPLAY/date_time.h"
#include "_ROBO/_DISPLAY/parameter.h"
#include "_ROBO/_HOME/_ROOM/globals.h"
#include "_ROBO/_HOME/_ROOM/room.h"
#include "_ROBO/_HOME/_ROOM/settings.h"
#include "_ROBO/_HOME/_ROOM/buttons.h"
#include "_ROBO/_HOME/_ROOM/CLI.h"
#include "_ROBO/_HOME/_ROOM/_MQTT/processor.h"
#include "_ROBO/_HOME/_ROOM/_DISPLAY/WST.h"

const char* __firmware_version = "5.0.1";

static constexpr auto __TAG = "ROOM";
static constexpr auto __app_main_delay_millis = 5;
static constexpr auto __RESET_gpio_num = GPIO_NUM_23;
static constexpr auto __I2C_SDA_gpio_num = GPIO_NUM_21;
static constexpr auto __I2C_SCL_gpio_num = GPIO_NUM_22;
static constexpr auto __IR_gpio_num = GPIO_NUM_19;
static constexpr auto __TIMER_frequency_hz = 1000000;
static constexpr auto __TIMER_alarm_count = 1000;
static constexpr auto __sensors_update_interval_seconds = 1;

// BASE
static ROBO_NVS_SPIFFS _BASE_NVS;
static ROOM_settings _BASE_settings(_BASE_NVS);

// SYSTEM
namespace __SYSTEM
{
	struct __GPIO_NUM
	{
		static constexpr gpio_num_t K1 = GPIO_NUM_32;
		static constexpr gpio_num_t K2 = GPIO_NUM_27;
		static constexpr gpio_num_t K3 = GPIO_NUM_13;
		static constexpr gpio_num_t L1 = GPIO_NUM_18;
		static constexpr gpio_num_t L2 = GPIO_NUM_17;
		static constexpr gpio_num_t L3 = GPIO_NUM_16;
		static constexpr gpio_num_t L4 = GPIO_NUM_4;
	};
	bool _K1_state{false};
	bool _K2_state{false};
	bool _K3_state{false};
	bool _L1_state{false};
	bool _L2_state{false};
	bool _L3_state{false};
	bool _L4_state{false};
	static bool IRAM_ATTR ISR(gptimer_handle_t gptimer_handle, const gptimer_alarm_event_data_t* gptimer_alarm_event_data, void* user_ctx)
	{
		ROOM_buttons::ISR();
		return false;
	}
}

static ROBO_IPS_240x240_I2C _IPS_240x240(_BASE_settings);
static ROBO_DS3231 _SYSTEM_DS3231(_BASE_settings);
static ROBO_WIFI _SYSTEM_WIFI(_BASE_settings);
static ROBO_SNTP_protocol _SYSTEM_SNTP_protocol(_BASE_settings);
static ROBO_SNTP _SYSTEM_SNTP(_BASE_settings, _SYSTEM_SNTP_protocol);
static ROBO_AHT21 _SYSTEM_AHT21(_BASE_settings);
static ROBO_BMP280 _SYSTEM_BMP280(_BASE_settings);
static ROBO_IR_NEC _SYSTEM_IR_NEC(_BASE_settings, __IR_gpio_num);
static ROBO_gptimer _SYSTEM_gptimer(__TIMER_frequency_hz, __TIMER_alarm_count, __SYSTEM::ISR);
static ROOM_buttons _SYSTEM_buttons(_BASE_settings);
static ROOM _SYSTEM_room(_BASE_settings, _SYSTEM_AHT21, _SYSTEM_BMP280);
static ROOM_CLI _SYSTEM_CLI(_BASE_settings, _SYSTEM_room);
static auto& _SYSTEM_MQTT_topics = ROOM_MQTT_topics::instance();
static auto& _SYSTEM_MQTT_processor = ROOM_MQTT_processor::instance(_BASE_settings, _SYSTEM_MQTT_topics, _SYSTEM_room);

namespace __SYSTEM
{
	static constexpr auto __RC_address = 0;
	struct __RC_commands
	{
		static constexpr auto arrow_up = 24;
		static constexpr auto arrow_left = 8;
		static constexpr auto OK = 28;
		static constexpr auto arrow_right = 90;
		static constexpr auto arrow_down = 82;
		static constexpr auto digit_1 = 69;
		static constexpr auto digit_2 = 70;
		static constexpr auto digit_3 = 71;
		static constexpr auto digit_4 = 68;
		static constexpr auto digit_5 = 64;
		static constexpr auto digit_6 = 67;
		static constexpr auto digit_7 = 7;
		static constexpr auto digit_8 = 21;
		static constexpr auto digit_9 = 9;
		static constexpr auto asterisk = 22;
		static constexpr auto digit_0 = 25;
		static constexpr auto number = 13;
	};
	static void process_RC()
	{
		if (const auto packet = _SYSTEM_IR_NEC.next_packet())
		{
			if (!packet->_repeat && __RC_address == packet->_address)
			{
				switch (packet->_command)
				{
					case __RC_commands::arrow_up:
						{
							if (_BASE_settings.heating_enabled())
							{
								_BASE_settings.step_up_automatic_temperature();
							}
							break;
						}
					case __RC_commands::arrow_left:
						{
							_SYSTEM_room.set_S_connection_overriden(true);
							break;
						}
					case __RC_commands::OK:
						{
							_BASE_settings.toggle_display_mode();
							break;
						}
					case __RC_commands::arrow_right:
						{
							_SYSTEM_room.set_S_connection_overriden(false);
							break;
						}
					case __RC_commands::arrow_down:
						{
							if (_BASE_settings.heating_enabled())
							{
								_BASE_settings.step_down_automatic_temperature();
							}
							break;
						}
					case __RC_commands::digit_1:
						{
							_BASE_settings.set_light_state(ROOM_settings::__lights::_1, ROBO_settings::__toggle);
							break;
						}
					case __RC_commands::digit_2:
						{
							_BASE_settings.set_light_state(ROOM_settings::__lights::_2, ROBO_settings::__toggle);
							break;
						}
					case __RC_commands::digit_3:
						{
							_BASE_settings.set_light_state(ROOM_settings::__lights::_3, ROBO_settings::__toggle);
							break;
						}
					case __RC_commands::digit_4:
						{
							_BASE_settings.set_light_state(ROOM_settings::__lights::_4, ROBO_settings::__toggle);
							break;
						}
					case __RC_commands::digit_5:
						{
							// Not defined
							break;
						}
					case __RC_commands::digit_6:
						{
							// Not defined
							break;
						}
					case __RC_commands::digit_7:
						{
							_BASE_settings.set_RS_state(ROBO_settings::__toggle);
							break;
						}
					case __RC_commands::digit_8:
						{
							_BASE_settings.set_RS_state(true);
							break;
						}
					case __RC_commands::digit_9:
						{
							_BASE_settings.set_RS_state(false);
							break;
						}
					case __RC_commands::asterisk:
						{
							_BASE_settings.set_heating_mode(ROOM_settings::__heating_modes::automatic);
							break;
						}
					case __RC_commands::digit_0:
						{
							_BASE_settings.set_heating_mode(ROOM_settings::__heating_modes::manual);
							break;
						}
					case __RC_commands::number:
						{
							_BASE_settings.set_heating_mode(ROOM_settings::__heating_modes::off);
							break;
						}
				}
			}
		}
	}
	void process_RS_timer()
	{
		if (_BASE_settings.RS_enabled() && _BASE_settings.RS_timer_enabled())
		{
			const int current_hour = ROBO_date_time::hour();
			const uint8_t RS_timer_hour_on = _BASE_settings.RS_timer_hour_on();
			const uint8_t RS_timer_hour_off = _BASE_settings.RS_timer_hour_off();
			const bool RS_state = RS_timer_hour_off >= RS_timer_hour_on ? (current_hour >= RS_timer_hour_on) && (current_hour <= RS_timer_hour_off) : !((current_hour > RS_timer_hour_off) && (current_hour < RS_timer_hour_on));
			_BASE_settings.set_RS_state(RS_state, true);
		}
	}
	void set_pins()
	{
		// K1 (power relay)
		const bool power_status = _SYSTEM_room.power_status();
		bool K1_state = false;
		switch (_BASE_settings.power_relay_mode())
		{
			case ROOM_settings::__power_relay::modes::heating:
				{
					K1_state = (_BASE_settings.heating_mode() != ROOM_settings::__heating_modes::off) && power_status;
					break;
				}
			case ROOM_settings::__power_relay::modes::RS:
				{
					K1_state = _BASE_settings.RS_state() && power_status;
					break;
				}
		}
		if (_K1_state != K1_state)
		{
			_K1_state = K1_state;
			ROBO_GPIO::set_level(__SYSTEM::__GPIO_NUM::K1, ROBO_GPIO::to_level(_K1_state));
		}
		// K2, K3 (heaters)
		bool K2_state = false;
		bool K3_state = false;
		if (_BASE_settings.heating_enabled() && _BASE_settings.heating_mode() == ROOM_settings::__heating_modes::automatic)
		{
			K2_state = _SYSTEM_room.heating_state() && power_status;
			K3_state = K2_state && _BASE_settings.max_heaters() == __max_heaters;
		}
		if (_K2_state != K2_state)
		{
			_K2_state = K2_state;
			ROBO_GPIO::set_level(__SYSTEM::__GPIO_NUM::K2, ROBO_GPIO::to_level(_K2_state));
		}
		if (_K3_state != K3_state)
		{
			_K3_state = K3_state;
			ROBO_GPIO::set_level(__SYSTEM::__GPIO_NUM::K3, ROBO_GPIO::to_level(_K3_state));
		}
		// L1, L2, L3, L4 (lights)
		const bool L1_state = _BASE_settings.light_state(ROOM_settings::__lights::_1);
		if (_L1_state != L1_state)
		{
			_L1_state = L1_state;
			ROBO_GPIO::set_level(__SYSTEM::__GPIO_NUM::L1, ROBO_GPIO::to_level(_L1_state));
		}
		const bool L2_state = _BASE_settings.light_state(ROOM_settings::__lights::_2);
		if (_L2_state != L2_state)
		{
			_L2_state = L2_state;
			ROBO_GPIO::set_level(__SYSTEM::__GPIO_NUM::L2, ROBO_GPIO::to_level(_L2_state));
		}
		const bool L3_state = _BASE_settings.light_state(ROOM_settings::__lights::_3);
		if (_L3_state != L3_state)
		{
			_L3_state = L3_state;
			ROBO_GPIO::set_level(__SYSTEM::__GPIO_NUM::L3, ROBO_GPIO::to_level(_L3_state));
		}
		const bool L4_state = _BASE_settings.light_state(ROOM_settings::__lights::_4);
		if (_L4_state != L4_state)
		{
			_L4_state = L4_state;
			ROBO_GPIO::set_level(__SYSTEM::__GPIO_NUM::L4, ROBO_GPIO::to_level(_L4_state));
		}
	}
}

// DISPLAY
namespace __DISPLAY
{
	struct __characters
	{
		static constexpr auto cross = "\x2";
		static constexpr auto play = "\x3";
		static constexpr auto stop = "\x5";
		static constexpr auto on = "\x6";
		static constexpr auto off = "\x7";
		static constexpr auto on_off = "\x8";
	};
	struct __L
	{
		static constexpr auto id_1 = 0;
		static constexpr auto id_2 = 1;
		static constexpr auto id_3 = 2;
		static constexpr auto id_4 = 3;
	};
}

static ROBO_DISPLAY_WIFI _DISPLAY_WIFI(_BASE_settings, _IPS_240x240);
static ROBO_DISPLAY_MQTT _DISPLAY_MQTT(_BASE_settings, _IPS_240x240, _SYSTEM_MQTT_processor);
static ROBO_DISPLAY_SNTP _DISPLAY_SNTP(_BASE_settings, _IPS_240x240, _SYSTEM_SNTP);
static ROBO_DISPLAY_date_time _DISPLAY_date_time(_BASE_settings, _IPS_240x240);
static ROBO_DISPLAY_parameter _DISPLAY_T(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 156,
			._position_Y = 32,
			._length = 2,
			._text = "T "
		},
		._value
		{
			._length = 5
		}
	}
);
static ROBO_DISPLAY_parameter _DISPLAY_H(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 156,
			._position_Y = 48,
			._length = 2,
			._text = "H "
		},
		._value
		{
			._length = 5
		}
	}
);
static ROBO_DISPLAY_parameter _DISPLAY_P(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 156,
			._position_Y = 64,
			._length = 2,
			._text = "P "
		},
		._value
		{
			._length = 5
		}
	}
);
static ROBO_DISPLAY_parameter _DISPLAY_A(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 156,
			._position_Y = 80,
			._length = 2,
			._text = "A "
		},
		._value
		{
			._length = 5
		}
	}
);
static ROBO_DISPLAY_parameter _DISPLAY_HM(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 0,
			._position_Y = 224,
			._length = 2,
			._text = "HM"
		},
		._value
		{
			._font = ROBO_IPS_240x240::_font_6x8_special,
			._length = 1
		}
	}
);
static ROBO_DISPLAY_parameter _DISPLAY_S(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 36,
			._position_Y = 224,
			._length = 1,
			._text = "S"
		},
		._value
		{
			._font = ROBO_IPS_240x240::_font_6x8_special,
			._length = 1
		}
	}
);
static ROBO_DISPLAY_parameter _DISPLAY_RS(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 60,
			._position_Y = 224,
			._length = 2,
			._text = "RS"
		},
		._value
		{
			._font = ROBO_IPS_240x240::_font_6x8_special,
			._length = 1
		}
	}
);
static ROBO_DISPLAY_parameter _DISPLAY_RS_timer(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 108,
			._position_Y = 208
		},
		._value
		{
			._color = ROBO_IPS_240x240::__color_MAIN_DARK,
			._length = 11
		}
	}
);
static ROBO_DISPLAY_parameter _DISPLAY_L1(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 144,
			._position_Y = 224,
			._length = 1,
			._text = "1"
		},
		._value
		{
			._font = ROBO_IPS_240x240::_font_6x8_special,
			._length = 1
		}
	}
);
static ROBO_DISPLAY_parameter _DISPLAY_L2(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 168,
			._position_Y = 224,
			._length = 1,
			._text = "2"
		},
		._value
		{
			._font = ROBO_IPS_240x240::_font_6x8_special,
			._length = 1
		}
	}
);
static ROBO_DISPLAY_parameter _DISPLAY_L3(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 192,
			._position_Y = 224,
			._length = 1,
			._text = "3"
		},
		._value
		{
			._font = ROBO_IPS_240x240::_font_6x8_special,
			._length = 1
		}
	}
);
static ROBO_DISPLAY_parameter _DISPLAY_L4(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 216,
			._position_Y = 224,
			._length = 1,
			._text = "4"
		},
		._value
		{
			._font = ROBO_IPS_240x240::_font_6x8_special,
			._length = 1
		}
	}
);
static ROBO_DISPLAY_parameter _DISPLAY_PS(_BASE_settings, _IPS_240x240,
	{
		._header
		{
			._position_X = 114,
			._position_Y = 0
		},
		._value
		{
			._length = 3
		}
	}
);
static ROOM_DISPLAY_WST _DISPLAY_WST(_BASE_settings, _IPS_240x240, _SYSTEM_MQTT_processor, _SYSTEM_AHT21, _SYSTEM_BMP280);

namespace __DISPLAY
{
	static void set_A()
	{
		_DISPLAY_A.set_visible(_BASE_settings.heating_enabled());
		const float A_T = _BASE_settings.automatic_temperature();
		_DISPLAY_A.set_value(std::format("{}{:4.1f}", A_T < 0.0 ? "-" : (0.0 == A_T) ? " " : "+", std::abs(A_T)));
	}
	static void set_HMS()
	{
		_DISPLAY_HM.set_visible(_BASE_settings.heating_enabled());
		const bool disabled = !_SYSTEM_room.power_status() && (_BASE_settings.heating_mode() != ROOM_settings::__heating_modes::off);
		_DISPLAY_HM.set_disabled(disabled);
		_DISPLAY_S.set_visible(_BASE_settings.heating_enabled());
		_DISPLAY_S.set_disabled(disabled);
		switch (_BASE_settings.heating_mode())
		{
			case ROOM_settings::__heating_modes::off:
				{
					_DISPLAY_HM.set_value_color(ROBO_IPS_240x240::__color_RED);
					_DISPLAY_HM.set_value(__characters::cross);
					_DISPLAY_S.set_value_color(ROBO_IPS_240x240::__color_RED);
					_DISPLAY_S.set_value(__characters::cross);
					break;
				}
			case ROOM_settings::__heating_modes::manual:
				{
					_DISPLAY_HM.set_value_color(ROBO_IPS_240x240::__color_YELLOW);
					_DISPLAY_HM.set_value(__characters::stop);
					_DISPLAY_S.set_value_color(ROBO_IPS_240x240::__color_YELLOW);
					_DISPLAY_S.set_value(__characters::play);
					break;
				}
			case ROOM_settings::__heating_modes::automatic:
				{
					_DISPLAY_HM.set_value_color(ROBO_IPS_240x240::__color_GREEN);
					_DISPLAY_HM.set_value(__characters::on_off);
					_DISPLAY_S.set_value_color(_SYSTEM_room.heating_state() ? ROBO_IPS_240x240::__color_RED : ROBO_IPS_240x240::__color_OFF);
					_DISPLAY_S.set_value(_SYSTEM_room.heating_state() ? __characters::on : __characters::off);
					break;
				}
		}
	}
	static void set_RS()
	{
		_DISPLAY_RS.set_visible(_BASE_settings.RS_enabled());
		_DISPLAY_RS.set_disabled(!_SYSTEM_room.power_status());
		_DISPLAY_RS.set_header(std::format("{:2}", _BASE_settings.RS_name()));
		_DISPLAY_RS.set_value_color(_BASE_settings.RS_state() ? ROBO_IPS_240x240::__color_GREEN : ROBO_IPS_240x240::__color_OFF);
		_DISPLAY_RS.set_value(_BASE_settings.RS_state() ? __characters::on : __characters::off);
	}
	static void set_RS_timer()
	{
		const bool visible = _BASE_settings.RS_enabled() && _BASE_settings.RS_timer_enabled();
		_DISPLAY_RS_timer.set_visible(visible);
		if (visible)
		{
			_DISPLAY_RS_timer.set_value(std::format("{:02d}:00-{:02d}:59", _BASE_settings.RS_timer_hour_on(), _BASE_settings.RS_timer_hour_off()));
		}
	}
	static void set_L1()
	{
		_DISPLAY_L1.set_visible(_BASE_settings.light_exists(__DISPLAY::__L::id_1));
		_DISPLAY_L1.set_value_color(_BASE_settings.light_state(__DISPLAY::__L::id_1) ? ROBO_IPS_240x240::__color_GREEN : ROBO_IPS_240x240::__color_OFF);
		_DISPLAY_L1.set_value(_BASE_settings.light_state(__DISPLAY::__L::id_1) ? __characters::on : __characters::off);
	}
	static void set_L2()
	{
		_DISPLAY_L2.set_visible(_BASE_settings.light_exists(__DISPLAY::__L::id_2));
		_DISPLAY_L2.set_value_color(_BASE_settings.light_state(__DISPLAY::__L::id_2) ? ROBO_IPS_240x240::__color_GREEN : ROBO_IPS_240x240::__color_OFF);
		_DISPLAY_L2.set_value(_BASE_settings.light_state(__DISPLAY::__L::id_2) ? __characters::on : __characters::off);
	}
	static void set_L3()
	{
		_DISPLAY_L3.set_visible(_BASE_settings.light_exists(__DISPLAY::__L::id_3));
		_DISPLAY_L3.set_value_color(_BASE_settings.light_state(__DISPLAY::__L::id_3) ? ROBO_IPS_240x240::__color_GREEN : ROBO_IPS_240x240::__color_OFF);
		_DISPLAY_L3.set_value(_BASE_settings.light_state(__DISPLAY::__L::id_3) ? __characters::on : __characters::off);
	}
	static void set_L4()
	{
		_DISPLAY_L4.set_visible(_BASE_settings.light_exists(__DISPLAY::__L::id_4));
		_DISPLAY_L4.set_value_color(_BASE_settings.light_state(__DISPLAY::__L::id_4) ? ROBO_IPS_240x240::__color_GREEN : ROBO_IPS_240x240::__color_OFF);
		_DISPLAY_L4.set_value(_BASE_settings.light_state(__DISPLAY::__L::id_4) ? __characters::on : __characters::off);
	}
	static void set_PS()
	{
		if (_SYSTEM_room.S_connection_overriden())
		{
			_DISPLAY_PS.set_value_color(HOME::__DISPLAY::S_connection::colors::overriden);
			_DISPLAY_PS.set_value(HOME::__DISPLAY::S_connection::headers::overriden);
		}
		else
		{
			switch (_SYSTEM_room.S_connection())
			{
				case HOME::__S_connection::unknown:
					{
						_DISPLAY_PS.set_value_color(HOME::__DISPLAY::S_connection::colors::unknown);
						_DISPLAY_PS.set_value(HOME::__DISPLAY::S_connection::headers::unknown);
						break;
					}
				case HOME::__S_connection::line:
					{
						_DISPLAY_PS.set_value_color(HOME::__DISPLAY::S_connection::colors::line);
						_DISPLAY_PS.set_value(HOME::__DISPLAY::S_connection::headers::line);
						break;
					}
				case HOME::__S_connection::generator:
					{
						_DISPLAY_PS.set_value_color(HOME::__DISPLAY::S_connection::colors::generator);
						_DISPLAY_PS.set_value(HOME::__DISPLAY::S_connection::headers::generator);
						break;
					}
			}
		}
	}
}

extern "C" void app_main()
{
	// INiTIALIZATION
	
	// BASE
	ROBO_esp::reset_backtrace();
	ROBO_GPIO::initialize();
	ROBO_GPIO::set_input_pullup(__RESET_gpio_num);
	ROBO_GPIO::set_output(__SYSTEM::__GPIO_NUM::K1);
	ROBO_GPIO::set_output(__SYSTEM::__GPIO_NUM::K2);
	ROBO_GPIO::set_output(__SYSTEM::__GPIO_NUM::K3);
	ROBO_GPIO::set_output(__SYSTEM::__GPIO_NUM::L1);
	ROBO_GPIO::set_output(__SYSTEM::__GPIO_NUM::L2);
	ROBO_GPIO::set_output(__SYSTEM::__GPIO_NUM::L3);
	ROBO_GPIO::set_output(__SYSTEM::__GPIO_NUM::L4);
	ROBO_NVS::initialize();
	ROBO_SPIFFS::mount();
	ESP_ERROR_CHECK(ROBO_I2C::initialize(__I2C_SDA_gpio_num, __I2C_SCL_gpio_num));
	ESP_ERROR_CHECK(_BASE_NVS.initialize());
	_BASE_settings.set_RESET(ROBO_GPIO::get_level(__RESET_gpio_num) == ROBO_GPIO::__level::LOW);
	ESP_ERROR_CHECK(_BASE_settings.initialize());
	ROBO_flags::settings_changed.set();
	ROBO_date_time::TZ_set(_BASE_settings.TZ());
	ROBO_date_time::set();

	// SYSTEM
	if (const esp_err_t err = _SYSTEM_DS3231.initialize(); err != ESP_OK)
	{
		ESP_LOGW(__TAG, "DS3231 init failed: %s", esp_err_to_name(err));
	}
	_SYSTEM_WIFI.initialize();
	_SYSTEM_SNTP.initialize();
	_SYSTEM_AHT21.initialize();
	_SYSTEM_AHT21.set_interval_seconds(__sensors_update_interval_seconds);
	_SYSTEM_BMP280.initialize();
	_SYSTEM_BMP280.set_interval_seconds(__sensors_update_interval_seconds);
	ESP_ERROR_CHECK(_SYSTEM_IR_NEC.initialize());
	ESP_ERROR_CHECK(_SYSTEM_buttons.initialize());
	_SYSTEM_gptimer.start();
	_SYSTEM_room.update_heating_state();
	__SYSTEM::set_pins();
	ESP_ERROR_CHECK(_SYSTEM_CLI.initialize());
	_SYSTEM_MQTT_topics.set_SITE_UNIT(_BASE_settings.MQTT_site(), _BASE_settings.MQTT_unit());
	ESP_ERROR_CHECK(_SYSTEM_MQTT_processor.initialize());

	// DISPLAY
	if (const esp_err_t err = _IPS_240x240.initialize(); err != ESP_OK)
	{
		ESP_LOGW(__TAG, "IPS_240x240 init failed: %s", esp_err_to_name(err));
	}
	_IPS_240x240.set_striked_out_color(ROBO_IPS_240x240::__color_RED);
	_DISPLAY_WIFI.initialize();
	_DISPLAY_MQTT.initialize();
	_DISPLAY_SNTP.initialize();
	_DISPLAY_date_time.initialize();
	_DISPLAY_WST.initialize();
	_IPS_240x240.set_mode(_BASE_settings.display_mode());
	_IPS_240x240.set_detect_range(_BASE_settings.display_detect_range());
	_IPS_240x240.set_delay(_BASE_settings.display_delay());

	// MAIN LOOP
	for (;;)
	{
		// PROCESS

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
		_SYSTEM_WIFI.process();
		_SYSTEM_SNTP.process();
		_SYSTEM_AHT21.process();
		_SYSTEM_BMP280.process();
		_SYSTEM_IR_NEC.process();
		_SYSTEM_buttons.process();
		_SYSTEM_CLI.process();
		_SYSTEM_MQTT_processor.process();

		// ACTIONS
		_SYSTEM_room.process_S_connection();
		__SYSTEM::process_RC();
		_SYSTEM_room.update_heating_state();
		__SYSTEM::process_RS_timer();
		__SYSTEM::set_pins();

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
		if (ROOM_settings::__fields::heating_mode.is_set_reset())
		{
			ROOM_MQTT_processor::__publish::heating_state.set();
		}
		if (ROOM_settings::__fields::power_relay_mode.is_set_reset())
		{
			ROOM_MQTT_processor::__publish::heating_state.set();
			ROOM_MQTT_processor::__publish::RS_state.set();
		}
		if (ROOM_settings::__fields::RS_state.is_set_reset())
		{
			ROOM_MQTT_processor::__publish::RS_state.set();
		}

		// EVENTS
		if (ROBO_SNTP::__flags::time_updated.is_set_reset())
		{
			const esp_err_t err = _SYSTEM_DS3231.update();
			if (err != ESP_OK)
			{
				ESP_LOGW(__TAG, "DS3231 update failed: %s", esp_err_to_name(err));
			}
		}
		if (_SYSTEM_AHT21.ready())
		{
			const __type_float_optional T = _SYSTEM_AHT21.temperature();
			_DISPLAY_T.set_value(T ? __type_string_optional(std::string(T < 0.0 ? "-" : (0.0 == T) ? " " : "+") + std::format("{:4.1f}", std::abs(*T))) : std::nullopt);
			const __type_float_optional H = _SYSTEM_AHT21.humidity();
			_DISPLAY_H.set_value(H ? __type_string_optional(std::format("{:5.1f}", std::abs(*H))) : std::nullopt);
			HOME_MQTT_processor::__publish::temperature.set();
			HOME_MQTT_processor::__publish::humidity.set();
		}
		if (_SYSTEM_BMP280.ready())
		{
			const __type_float_optional P = _SYSTEM_BMP280.pressure_mmHg();
			_DISPLAY_P.set_value(P ? __type_string_optional(std::format("{:5.1f}", std::abs(*P))) : std::nullopt);
			HOME_MQTT_processor::__publish::pressure.set();
		}
		if (ROBO_flags::restart.is_set_reset())
		{
			esp_restart();
		}

		// DISPLAY
		_IPS_240x240.process();
		_DISPLAY_WIFI.process();
		_DISPLAY_MQTT.process();
		_DISPLAY_SNTP.process();
		_DISPLAY_date_time.process();
		_DISPLAY_T.process();
		_DISPLAY_H.process();
		_DISPLAY_P.process();
		__DISPLAY::set_A();
		_DISPLAY_A.process();
		__DISPLAY::set_HMS();
		_DISPLAY_HM.process();
		_DISPLAY_S.process();
		__DISPLAY::set_RS();
		_DISPLAY_RS.process();
		__DISPLAY::set_RS_timer();
		_DISPLAY_RS_timer.process();
		__DISPLAY::set_L1();
		_DISPLAY_L1.process();
		__DISPLAY::set_L2();
		_DISPLAY_L2.process();
		__DISPLAY::set_L3();
		_DISPLAY_L3.process();
		__DISPLAY::set_L4();
		_DISPLAY_L4.process();
		__DISPLAY::set_PS();
		_DISPLAY_PS.process();
		_DISPLAY_WST.process();

		// DUBUG #0: display range
		if (_IPS_240x240.range_changed())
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
