#include <format>
#include <cmath>
#include <esp_system.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "_ROBO/NVS.h"
#include "_ROBO/I2C.h"
#include <algorithm>
#include <esp_log.h>
#include "_ROBO/log.h"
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
#include "_ROBO/base_thread.h"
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

const char* FIRMWARE_VERSION = "5.0.3";

static constexpr auto TAG{"ROOM"};
static constexpr auto APP_MAIN_DELAY_MILLIS{5};
static constexpr auto RESET_GPIO_NUM{GPIO_NUM_23};
static constexpr auto I2C_SDA_GPIO_NUM{GPIO_NUM_21};
static constexpr auto I2C_SCL_GPIO_NUM{GPIO_NUM_22};
static constexpr auto IR_GPIO_NUM{GPIO_NUM_19};
static constexpr auto TIMER_FREQUENCY_HZ{1000000};
static constexpr auto TIMER_ALARM_COUNT{1000};
static constexpr auto SENSORS_UPDATE_INTERVAL_SECONDS{1};
static constexpr auto TIMER_1_SECOND_INTERVAL_SECONDS{1};

// BASE
static ROBO_NVS_SPIFFS BASE_NVS;
static ROOM_settings BASE_settings(BASE_NVS);

// SYSTEM
namespace SYSTEM
{
	struct GPIO_NUM
	{
		static constexpr gpio_num_t K1{GPIO_NUM_32};
		static constexpr gpio_num_t K2{GPIO_NUM_27};
		static constexpr gpio_num_t K3{GPIO_NUM_13};
		static constexpr gpio_num_t L1{GPIO_NUM_18};
		static constexpr gpio_num_t L2{GPIO_NUM_17};
		static constexpr gpio_num_t L3{GPIO_NUM_16};
		static constexpr gpio_num_t L4{GPIO_NUM_4};
	};
	bool K1_output_state{false};
	bool K2_output_state{false};
	bool K3_output_state{false};
	bool L1_output_state{false};
	bool L2_output_state{false};
	bool L3_output_state{false};
	bool L4_output_state{false};
	static bool IRAM_ATTR ISR(gptimer_handle_t gptimer_handle, const gptimer_alarm_event_data_t* gptimer_alarm_event_data, void* user_ctx)
	{
		ROOM_buttons::ISR();
		return false;
	}
}

static ROBO_IPS_240x240_I2C IPS_240x240(BASE_settings);
static ROBO_DS3231 SYSTEM_DS3231(BASE_settings);
static ROBO_SNTP_protocol SYSTEM_SNTP_protocol(BASE_settings);
ROBO_SNTP& SYSTEM_SNTP = ROBO_SNTP::instance(BASE_settings, SYSTEM_SNTP_protocol);
static ROBO_AHT21 SYSTEM_AHT21(BASE_settings);
static ROBO_BMP280 SYSTEM_BMP280(BASE_settings);
static ROBO_gptimer SYSTEM_gptimer(TIMER_FREQUENCY_HZ, TIMER_ALARM_COUNT, SYSTEM::ISR);
ROOM_buttons& SYSTEM_buttons = ROOM_buttons::instance(BASE_settings);
static ROOM SYSTEM_room(BASE_settings, SYSTEM_AHT21, SYSTEM_BMP280);
ROOM_CLI& SYSTEM_CLI = ROOM_CLI::instance(BASE_settings, SYSTEM_room);
static auto& SYSTEM_MQTT_topics = ROOM_MQTT_topics::instance();
static auto& SYSTEM_MQTT_processor = ROOM_MQTT_processor::instance(BASE_settings, SYSTEM_MQTT_topics, SYSTEM_room);
static ROBO_base_thread SYSTEM_timer_1_second;

namespace SYSTEM
{
	static constexpr auto RC_ADDRESS{0};
	struct RC_COMMANDS
	{
		static constexpr auto ARROW_UP{24};
		static constexpr auto ARROW_LEFT{8};
		static constexpr auto OK{28};
		static constexpr auto ARROW_RIGHT{90};
		static constexpr auto ARROW_DOWN{82};
		static constexpr auto DIGIT_1{69};
		static constexpr auto DIGIT_2{70};
		static constexpr auto DIGIT_3{71};
		static constexpr auto DIGIT_4{68};
		static constexpr auto DIGIT_5{64};
		static constexpr auto DIGIT_6{67};
		static constexpr auto DIGIT_7{7};
		static constexpr auto DIGIT_8{21};
		static constexpr auto DIGIT_9{9};
		static constexpr auto ASTERISK{22};
		static constexpr auto DIGIT_0{25};
		static constexpr auto NUMBER{13};
	};
	static void process_RC()
	{
		if (const auto packet = ROBO_IR_NEC::next_packet())
		{
			if (!packet->m_repeat && RC_ADDRESS == packet->m_address)
			{
				switch (packet->m_command)
				{
					case RC_COMMANDS::ARROW_UP:
						{
							if (BASE_settings.heating_enabled())
							{
								BASE_settings.step_up_automatic_temperature();
							}
							break;
						}
					case RC_COMMANDS::ARROW_LEFT:
						{
							SYSTEM_room.set_S_connection_overriden(true);
							break;
						}
					case RC_COMMANDS::OK:
						{
							BASE_settings.toggle_display_mode();
							break;
						}
					case RC_COMMANDS::ARROW_RIGHT:
						{
							SYSTEM_room.set_S_connection_overriden(false);
							break;
						}
					case RC_COMMANDS::ARROW_DOWN:
						{
							if (BASE_settings.heating_enabled())
							{
								BASE_settings.step_down_automatic_temperature();
							}
							break;
						}
					case RC_COMMANDS::DIGIT_1:
						{
							BASE_settings.set_light_state(ROOM_settings::LIGHTS::VALUE_1, ROBO_settings::TOGGLE);
							break;
						}
					case RC_COMMANDS::DIGIT_2:
						{
							BASE_settings.set_light_state(ROOM_settings::LIGHTS::VALUE_2, ROBO_settings::TOGGLE);
							break;
						}
					case RC_COMMANDS::DIGIT_3:
						{
							BASE_settings.set_light_state(ROOM_settings::LIGHTS::VALUE_3, ROBO_settings::TOGGLE);
							break;
						}
					case RC_COMMANDS::DIGIT_4:
						{
							BASE_settings.set_light_state(ROOM_settings::LIGHTS::VALUE_4, ROBO_settings::TOGGLE);
							break;
						}
					case RC_COMMANDS::DIGIT_5:
						{
							// Not defined
							break;
						}
					case RC_COMMANDS::DIGIT_6:
						{
							// Not defined
							break;
						}
					case RC_COMMANDS::DIGIT_7:
						{
							BASE_settings.set_RS_state(ROBO_settings::TOGGLE);
							break;
						}
					case RC_COMMANDS::DIGIT_8:
						{
							BASE_settings.set_RS_state(true);
							break;
						}
					case RC_COMMANDS::DIGIT_9:
						{
							BASE_settings.set_RS_state(false);
							break;
						}
					case RC_COMMANDS::ASTERISK:
						{
							BASE_settings.set_heating_mode(ROOM_settings::HEATING_MODES::AUTOMATIC);
							break;
						}
					case RC_COMMANDS::DIGIT_0:
						{
							BASE_settings.set_heating_mode(ROOM_settings::HEATING_MODES::MANUAL);
							break;
						}
					case RC_COMMANDS::NUMBER:
						{
							BASE_settings.set_heating_mode(ROOM_settings::HEATING_MODES::OFF);
							break;
						}
				}
			}
		}
	}
	void process_RS_timer()
	{
		if (BASE_settings.RS_enabled() && BASE_settings.RS_timer_enabled())
		{
			const int current_hour = ROBO_date_time::hour();
			const uint8_t RS_timer_hour_on = BASE_settings.RS_timer_hour_on();
			const uint8_t RS_timer_hour_off = BASE_settings.RS_timer_hour_off();
			const bool RS_state = RS_timer_hour_off >= RS_timer_hour_on ? (current_hour >= RS_timer_hour_on) && (current_hour <= RS_timer_hour_off) : !((current_hour > RS_timer_hour_off) && (current_hour < RS_timer_hour_on));
			BASE_settings.set_RS_state(RS_state, true);
		}
	}
	void set_pins()
	{
		// K1 (power relay)
		const bool power_status = SYSTEM_room.power_status();
		bool K1_state = false;
		switch (BASE_settings.power_relay_mode())
		{
			case ROOM_settings::POWER_RELAY::MODES::HEATING:
				{
					K1_state = (BASE_settings.heating_mode() != ROOM_settings::HEATING_MODES::OFF) && power_status;
					break;
				}
			case ROOM_settings::POWER_RELAY::MODES::RS:
				{
					K1_state = BASE_settings.RS_state() && power_status;
					break;
				}
		}
		if (K1_output_state != K1_state)
		{
			K1_output_state = K1_state;
			ROBO_GPIO::set_level(SYSTEM::GPIO_NUM::K1, ROBO_GPIO::to_level(K1_output_state));
		}
		// K2, K3 (heaters)
		bool K2_state = false;
		bool K3_state = false;
		if (BASE_settings.heating_enabled() && BASE_settings.heating_mode() == ROOM_settings::HEATING_MODES::AUTOMATIC)
		{
			K2_state = SYSTEM_room.heating_state() && power_status;
			K3_state = K2_state && BASE_settings.max_heaters() == MAX_HEATERS;
		}
		if (K2_output_state != K2_state)
		{
			K2_output_state = K2_state;
			ROBO_GPIO::set_level(SYSTEM::GPIO_NUM::K2, ROBO_GPIO::to_level(K2_output_state));
		}
		if (K3_output_state != K3_state)
		{
			K3_output_state = K3_state;
			ROBO_GPIO::set_level(SYSTEM::GPIO_NUM::K3, ROBO_GPIO::to_level(K3_output_state));
		}
		// L1, L2, L3, L4 (lights)
		const bool L1_state = BASE_settings.light_state(ROOM_settings::LIGHTS::VALUE_1);
		if (L1_output_state != L1_state)
		{
			L1_output_state = L1_state;
			ROBO_GPIO::set_level(SYSTEM::GPIO_NUM::L1, ROBO_GPIO::to_level(L1_output_state));
		}
		const bool L2_state = BASE_settings.light_state(ROOM_settings::LIGHTS::VALUE_2);
		if (L2_output_state != L2_state)
		{
			L2_output_state = L2_state;
			ROBO_GPIO::set_level(SYSTEM::GPIO_NUM::L2, ROBO_GPIO::to_level(L2_output_state));
		}
		const bool L3_state = BASE_settings.light_state(ROOM_settings::LIGHTS::VALUE_3);
		if (L3_output_state != L3_state)
		{
			L3_output_state = L3_state;
			ROBO_GPIO::set_level(SYSTEM::GPIO_NUM::L3, ROBO_GPIO::to_level(L3_output_state));
		}
		const bool L4_state = BASE_settings.light_state(ROOM_settings::LIGHTS::VALUE_4);
		if (L4_output_state != L4_state)
		{
			L4_output_state = L4_state;
			ROBO_GPIO::set_level(SYSTEM::GPIO_NUM::L4, ROBO_GPIO::to_level(L4_output_state));
		}
	}
}

// DISPLAY
namespace DISPLAY
{
	struct CHARACTERS
	{
		static constexpr auto CROSS{"\x2"};
		static constexpr auto PLAY{"\x3"};
		static constexpr auto STOP{"\x5"};
		static constexpr auto ON{"\x6"};
		static constexpr auto OFF{"\x7"};
		static constexpr auto ON_OFF{"\x8"};
	};
	struct L
	{
		static constexpr auto ID_1{0};
		static constexpr auto ID_2{1};
		static constexpr auto ID_3{2};
		static constexpr auto ID_4{3};
	};
}

static ROBO_DISPLAY_WIFI DISPLAY_WIFI(BASE_settings, IPS_240x240);
static ROBO_DISPLAY_MQTT DISPLAY_MQTT(BASE_settings, IPS_240x240, SYSTEM_MQTT_processor);
static ROBO_DISPLAY_SNTP DISPLAY_SNTP(BASE_settings, IPS_240x240, SYSTEM_SNTP);
static ROBO_DISPLAY_date_time DISPLAY_date_time(BASE_settings, IPS_240x240);
static ROBO_DISPLAY_parameter DISPLAY_T(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 156,
			.m_position_Y = 32,
			.m_length = 2,
			.m_text = "T "
		},
		.m_value
		{
			.m_length = 5
		}
	}
);
static ROBO_DISPLAY_parameter DISPLAY_H(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 156,
			.m_position_Y = 48,
			.m_length = 2,
			.m_text = "H "
		},
		.m_value
		{
			.m_length = 5
		}
	}
);
static ROBO_DISPLAY_parameter DISPLAY_P(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 156,
			.m_position_Y = 64,
			.m_length = 2,
			.m_text = "P "
		},
		.m_value
		{
			.m_length = 5
		}
	}
);
static ROBO_DISPLAY_parameter DISPLAY_A(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 156,
			.m_position_Y = 80,
			.m_length = 2,
			.m_text = "A "
		},
		.m_value
		{
			.m_length = 5
		}
	}
);
static ROBO_DISPLAY_parameter DISPLAY_HM(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 0,
			.m_position_Y = 224,
			.m_length = 2,
			.m_text = "HM"
		},
		.m_value
		{
			.m_font = ROBO_IPS_240x240::FONT_6X8_SPECIAL,
			.m_length = 1
		}
	}
);
static ROBO_DISPLAY_parameter DISPLAY_S(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 36,
			.m_position_Y = 224,
			.m_length = 1,
			.m_text = "S"
		},
		.m_value
		{
			.m_font = ROBO_IPS_240x240::FONT_6X8_SPECIAL,
			.m_length = 1
		}
	}
);
static ROBO_DISPLAY_parameter DISPLAY_RS(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 60,
			.m_position_Y = 224,
			.m_length = 2,
			.m_text = "RS"
		},
		.m_value
		{
			.m_font = ROBO_IPS_240x240::FONT_6X8_SPECIAL,
			.m_length = 1
		}
	}
);
static ROBO_DISPLAY_parameter DISPLAY_RS_timer(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 108,
			.m_position_Y = 208
		},
		.m_value
		{
			.m_color = ROBO_IPS_240x240::COLOR_MAIN_DARK,
			.m_length = 11
		}
	}
);
static ROBO_DISPLAY_parameter DISPLAY_L1(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 144,
			.m_position_Y = 224,
			.m_length = 1,
			.m_text = "1"
		},
		.m_value
		{
			.m_font = ROBO_IPS_240x240::FONT_6X8_SPECIAL,
			.m_length = 1
		}
	}
);
static ROBO_DISPLAY_parameter DISPLAY_L2(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 168,
			.m_position_Y = 224,
			.m_length = 1,
			.m_text = "2"
		},
		.m_value
		{
			.m_font = ROBO_IPS_240x240::FONT_6X8_SPECIAL,
			.m_length = 1
		}
	}
);
static ROBO_DISPLAY_parameter DISPLAY_L3(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 192,
			.m_position_Y = 224,
			.m_length = 1,
			.m_text = "3"
		},
		.m_value
		{
			.m_font = ROBO_IPS_240x240::FONT_6X8_SPECIAL,
			.m_length = 1
		}
	}
);
static ROBO_DISPLAY_parameter DISPLAY_L4(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 216,
			.m_position_Y = 224,
			.m_length = 1,
			.m_text = "4"
		},
		.m_value
		{
			.m_font = ROBO_IPS_240x240::FONT_6X8_SPECIAL,
			.m_length = 1
		}
	}
);
static ROBO_DISPLAY_parameter DISPLAY_PS(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 114,
			.m_position_Y = 0
		},
		.m_value
		{
			.m_length = 3
		}
	}
);
static ROOM_DISPLAY_WST DISPLAY_WST(BASE_settings, IPS_240x240, SYSTEM_MQTT_processor, SYSTEM_AHT21, SYSTEM_BMP280);

namespace DISPLAY
{
	static void set_A()
	{
		DISPLAY_A.set_visible(BASE_settings.heating_enabled());
		const float A_T = BASE_settings.automatic_temperature();
		DISPLAY_A.set_value(std::format("{}{:4.1f}", A_T < 0.0 ? "-" : (0.0 == A_T) ? " " : "+", std::abs(A_T)));
	}
	static void set_HMS()
	{
		DISPLAY_HM.set_visible(BASE_settings.heating_enabled());
		const bool disabled = !SYSTEM_room.power_status() && (BASE_settings.heating_mode() != ROOM_settings::HEATING_MODES::OFF);
		DISPLAY_HM.set_disabled(disabled);
		DISPLAY_S.set_visible(BASE_settings.heating_enabled());
		DISPLAY_S.set_disabled(disabled);
		switch (BASE_settings.heating_mode())
		{
			case ROOM_settings::HEATING_MODES::OFF:
				{
					DISPLAY_HM.set_value_color(ROBO_IPS_240x240::COLOR_RED);
					DISPLAY_HM.set_value(CHARACTERS::CROSS);
					DISPLAY_S.set_value_color(ROBO_IPS_240x240::COLOR_RED);
					DISPLAY_S.set_value(CHARACTERS::CROSS);
					break;
				}
			case ROOM_settings::HEATING_MODES::MANUAL:
				{
					DISPLAY_HM.set_value_color(ROBO_IPS_240x240::COLOR_YELLOW);
					DISPLAY_HM.set_value(CHARACTERS::STOP);
					DISPLAY_S.set_value_color(ROBO_IPS_240x240::COLOR_YELLOW);
					DISPLAY_S.set_value(CHARACTERS::PLAY);
					break;
				}
			case ROOM_settings::HEATING_MODES::AUTOMATIC:
				{
					DISPLAY_HM.set_value_color(ROBO_IPS_240x240::COLOR_GREEN);
					DISPLAY_HM.set_value(CHARACTERS::ON_OFF);
					DISPLAY_S.set_value_color(SYSTEM_room.heating_state() ? ROBO_IPS_240x240::COLOR_RED : ROBO_IPS_240x240::COLOR_OFF);
					DISPLAY_S.set_value(SYSTEM_room.heating_state() ? CHARACTERS::ON : CHARACTERS::OFF);
					break;
				}
		}
	}
	static void set_RS()
	{
		DISPLAY_RS.set_visible(BASE_settings.RS_enabled());
		DISPLAY_RS.set_disabled(!SYSTEM_room.power_status());
		DISPLAY_RS.set_header(std::format("{:2}", BASE_settings.RS_name()));
		DISPLAY_RS.set_value_color(BASE_settings.RS_state() ? ROBO_IPS_240x240::COLOR_GREEN : ROBO_IPS_240x240::COLOR_OFF);
		DISPLAY_RS.set_value(BASE_settings.RS_state() ? CHARACTERS::ON : CHARACTERS::OFF);
	}
	static void set_RS_timer()
	{
		const bool visible = BASE_settings.RS_enabled() && BASE_settings.RS_timer_enabled();
		DISPLAY_RS_timer.set_visible(visible);
		if (visible)
		{
			DISPLAY_RS_timer.set_value(std::format("{:02d}:00-{:02d}:59", BASE_settings.RS_timer_hour_on(), BASE_settings.RS_timer_hour_off()));
		}
	}
	static void set_L1()
	{
		DISPLAY_L1.set_visible(BASE_settings.light_exists(DISPLAY::L::ID_1));
		DISPLAY_L1.set_value_color(BASE_settings.light_state(DISPLAY::L::ID_1) ? ROBO_IPS_240x240::COLOR_GREEN : ROBO_IPS_240x240::COLOR_OFF);
		DISPLAY_L1.set_value(BASE_settings.light_state(DISPLAY::L::ID_1) ? CHARACTERS::ON : CHARACTERS::OFF);
	}
	static void set_L2()
	{
		DISPLAY_L2.set_visible(BASE_settings.light_exists(DISPLAY::L::ID_2));
		DISPLAY_L2.set_value_color(BASE_settings.light_state(DISPLAY::L::ID_2) ? ROBO_IPS_240x240::COLOR_GREEN : ROBO_IPS_240x240::COLOR_OFF);
		DISPLAY_L2.set_value(BASE_settings.light_state(DISPLAY::L::ID_2) ? CHARACTERS::ON : CHARACTERS::OFF);
	}
	static void set_L3()
	{
		DISPLAY_L3.set_visible(BASE_settings.light_exists(DISPLAY::L::ID_3));
		DISPLAY_L3.set_value_color(BASE_settings.light_state(DISPLAY::L::ID_3) ? ROBO_IPS_240x240::COLOR_GREEN : ROBO_IPS_240x240::COLOR_OFF);
		DISPLAY_L3.set_value(BASE_settings.light_state(DISPLAY::L::ID_3) ? CHARACTERS::ON : CHARACTERS::OFF);
	}
	static void set_L4()
	{
		DISPLAY_L4.set_visible(BASE_settings.light_exists(DISPLAY::L::ID_4));
		DISPLAY_L4.set_value_color(BASE_settings.light_state(DISPLAY::L::ID_4) ? ROBO_IPS_240x240::COLOR_GREEN : ROBO_IPS_240x240::COLOR_OFF);
		DISPLAY_L4.set_value(BASE_settings.light_state(DISPLAY::L::ID_4) ? CHARACTERS::ON : CHARACTERS::OFF);
	}
	static void set_PS()
	{
		if (SYSTEM_room.S_connection_overriden())
		{
			DISPLAY_PS.set_value_color(HOME::DISPLAY::S_CONNECTION::COLORS::OVERRIDEN);
			DISPLAY_PS.set_value(HOME::DISPLAY::S_CONNECTION::HEADERS::OVERRIDEN);
		}
		else
		{
			switch (SYSTEM_room.S_connection())
			{
				case HOME::e_S_connection_states::UNKNOWN:
					{
						DISPLAY_PS.set_value_color(HOME::DISPLAY::S_CONNECTION::COLORS::UNKNOWN);
						DISPLAY_PS.set_value(HOME::DISPLAY::S_CONNECTION::HEADERS::UNKNOWN);
						break;
					}
				case HOME::e_S_connection_states::LINE:
					{
						DISPLAY_PS.set_value_color(HOME::DISPLAY::S_CONNECTION::COLORS::LINE);
						DISPLAY_PS.set_value(HOME::DISPLAY::S_CONNECTION::HEADERS::LINE);
						break;
					}
				case HOME::e_S_connection_states::GENERATOR:
					{
						DISPLAY_PS.set_value_color(HOME::DISPLAY::S_CONNECTION::COLORS::GENERATOR);
						DISPLAY_PS.set_value(HOME::DISPLAY::S_CONNECTION::HEADERS::GENERATOR);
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
	ROBO_GPIO::set_input_pullup(RESET_GPIO_NUM);
	ROBO_GPIO::set_output(SYSTEM::GPIO_NUM::K1);
	ROBO_GPIO::set_output(SYSTEM::GPIO_NUM::K2);
	ROBO_GPIO::set_output(SYSTEM::GPIO_NUM::K3);
	ROBO_GPIO::set_output(SYSTEM::GPIO_NUM::L1);
	ROBO_GPIO::set_output(SYSTEM::GPIO_NUM::L2);
	ROBO_GPIO::set_output(SYSTEM::GPIO_NUM::L3);
	ROBO_GPIO::set_output(SYSTEM::GPIO_NUM::L4);
	ROBO_NVS::initialize();
	ROBO_SPIFFS::mount();
	ROBO_ERROR_CHECK(ROBO_I2C::initialize(I2C_SDA_GPIO_NUM, I2C_SCL_GPIO_NUM));
	ROBO_ERROR_CHECK(BASE_NVS.initialize());
	BASE_settings.set_RESET(ROBO_GPIO::get_level(RESET_GPIO_NUM) == ROBO_GPIO::e_level::LOW);
	ROBO_ERROR_CHECK(BASE_settings.initialize());
	ROBO_flags::settings_changed.set();
	ROBO_date_time::TZ_set(BASE_settings.TZ());
	ROBO_date_time::set();

	// SYSTEM
	if (const esp_err_t err = SYSTEM_DS3231.initialize(); err != ESP_OK)
	{
		ESP_LOGW(TAG, "DS3231 init failed: %s", esp_err_to_name(err));
	}
	ROBO_WIFI::connect(BASE_settings.WIFI_SSID(), BASE_settings.WIFI_password(), BASE_settings.device_name());
	SYSTEM_SNTP.initialize();
	SYSTEM_AHT21.initialize();
	SYSTEM_AHT21.set_interval_seconds(SENSORS_UPDATE_INTERVAL_SECONDS);
	SYSTEM_BMP280.initialize();
	SYSTEM_BMP280.set_interval_seconds(SENSORS_UPDATE_INTERVAL_SECONDS);
	ROBO_ERROR_CHECK(ROBO_IR_NEC::initialize(IR_GPIO_NUM));
	ROBO_ERROR_CHECK(SYSTEM_buttons.initialize());
	SYSTEM_gptimer.start();
	SYSTEM_room.update_heating_state();
	SYSTEM::set_pins();
	ROBO_ERROR_CHECK(SYSTEM_CLI.initialize());
	SYSTEM_MQTT_topics.set_SITE_UNIT(BASE_settings.MQTT_site(), BASE_settings.MQTT_unit());
	ROBO_ERROR_CHECK(SYSTEM_MQTT_processor.initialize());
	SYSTEM_timer_1_second.set_interval_seconds(TIMER_1_SECOND_INTERVAL_SECONDS);
	SYSTEM_timer_1_second.set_as_timer();

	// DISPLAY
	if (const esp_err_t err = IPS_240x240.initialize(); err != ESP_OK)
	{
		ESP_LOGW(TAG, "IPS_240x240 init failed: %s", esp_err_to_name(err));
	}
	IPS_240x240.set_striked_out_color(ROBO_IPS_240x240::COLOR_RED);
	DISPLAY_WIFI.initialize();
	DISPLAY_MQTT.initialize();
	DISPLAY_SNTP.initialize();
	DISPLAY_date_time.initialize();
	DISPLAY_WST.initialize();
	IPS_240x240.set_mode(BASE_settings.display_mode());
	IPS_240x240.set_detect_range(BASE_settings.display_detect_range());
	IPS_240x240.set_delay(BASE_settings.display_delay());

	// MAIN LOOP
	for (;;)
	{
		// PROCESS

		// BASE
		if (BASE_settings.idle())
		{
			if (ROBO_flags::settings_changed.is_set_reset())
			{
				BASE_settings.write();
			}
		}
		BASE_settings.process();
		ROBO_date_time::set();

		// SYSTEM
		SYSTEM_DS3231.process();
		SYSTEM_SNTP.process();
		SYSTEM_AHT21.process();
		SYSTEM_BMP280.process();
		ROBO_IR_NEC::process();
		SYSTEM_buttons.process();
		SYSTEM_CLI.process();
		SYSTEM_MQTT_processor.set_range(IPS_240x240.online() ? uint16_optional_t{IPS_240x240.range()} : std::nullopt);
		SYSTEM_MQTT_processor.process();
		SYSTEM_timer_1_second.process();

		// ACTIONS
		SYSTEM_room.process_S_connection();
		SYSTEM::process_RC();
		SYSTEM_room.update_heating_state();
		SYSTEM::process_RS_timer();
		SYSTEM::set_pins();

		// FIELDS
		if (HOME_settings::s_fields::display_mode.is_set_reset())
		{
			IPS_240x240.set_mode(BASE_settings.display_mode());
			HOME_MQTT_processor::s_publish::display_mode.set();
		}
		if (HOME_settings::s_fields::display_detect_range.is_set_reset())
		{
			IPS_240x240.set_detect_range(BASE_settings.display_detect_range());
		}
		if (HOME_settings::s_fields::display_delay.is_set_reset())
		{
			IPS_240x240.set_delay(BASE_settings.display_delay());
		}
		if (ROOM_settings::s_fields::heating_mode.is_set_reset())
		{
			ROOM_MQTT_processor::s_publish::heating_state.set();
		}
		if (ROOM_settings::s_fields::power_relay_mode.is_set_reset())
		{
			ROOM_MQTT_processor::s_publish::heating_state.set();
			ROOM_MQTT_processor::s_publish::RS_state.set();
		}
		if (ROOM_settings::s_fields::RS_state.is_set_reset())
		{
			ROOM_MQTT_processor::s_publish::RS_state.set();
		}

		// EVENTS
		if (SYSTEM_timer_1_second.ready())
		{
			HOME_MQTT_processor::s_publish::range.set();
		}
		if (ROBO_SNTP::s_flags::time_updated.is_set_reset())
		{
			const esp_err_t err = SYSTEM_DS3231.update();
			if (err != ESP_OK)
			{
				ESP_LOGW(TAG, "DS3231 update failed: %s", esp_err_to_name(err));
			}
		}
		if (SYSTEM_AHT21.ready())
		{
			const float_optional_t T = SYSTEM_AHT21.temperature();
			DISPLAY_T.set_value(T ? string_optional_t(std::string(T < 0.0 ? "-" : (0.0 == T) ? " " : "+") + std::format("{:4.1f}", std::abs(*T))) : std::nullopt);
			const float_optional_t H = SYSTEM_AHT21.humidity();
			DISPLAY_H.set_value(H ? string_optional_t(std::format("{:5.1f}", std::abs(*H))) : std::nullopt);
			HOME_MQTT_processor::s_publish::temperature.set();
			HOME_MQTT_processor::s_publish::humidity.set();
		}
		if (SYSTEM_BMP280.ready())
		{
			const float_optional_t P = SYSTEM_BMP280.pressure_mmHg();
			DISPLAY_P.set_value(P ? string_optional_t(std::format("{:5.1f}", std::abs(*P))) : std::nullopt);
			HOME_MQTT_processor::s_publish::pressure.set();
		}
		if (ROBO_flags::restart.is_set_reset())
		{
			ROBO_log::write("Restart flag triggered", ROBO_log::e_level::WARNING);
			esp_restart();
		}

		// DISPLAY
		IPS_240x240.process();
		DISPLAY_WIFI.process();
		DISPLAY_MQTT.process();
		DISPLAY_SNTP.process();
		DISPLAY_date_time.process();
		DISPLAY_T.process();
		DISPLAY_H.process();
		DISPLAY_P.process();
		DISPLAY::set_A();
		DISPLAY_A.process();
		DISPLAY::set_HMS();
		DISPLAY_HM.process();
		DISPLAY_S.process();
		DISPLAY::set_RS();
		DISPLAY_RS.process();
		DISPLAY::set_RS_timer();
		DISPLAY_RS_timer.process();
		DISPLAY::set_L1();
		DISPLAY_L1.process();
		DISPLAY::set_L2();
		DISPLAY_L2.process();
		DISPLAY::set_L3();
		DISPLAY_L3.process();
		DISPLAY::set_L4();
		DISPLAY_L4.process();
		DISPLAY::set_PS();
		DISPLAY_PS.process();
		DISPLAY_WST.process();

		// DUBUG #0: display range
		if (IPS_240x240.range_changed())
		{
			ROBO_debug::set(0, std::to_string(IPS_240x240.range()));
		}

		// DEBUG: loop micros
		ROBO_debug::set_loop_micros();

		// DELAY
		vTaskDelay(std::max<TickType_t>(1, pdMS_TO_TICKS(APP_MAIN_DELAY_MILLIS)));
	}
}
