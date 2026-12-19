#include <algorithm>
#include <cmath>
#include <esp_heap_caps.h>
#include <esp_system.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "_ROBO/GPIO.h"
#include "_ROBO/I2C.h"
#include <esp_log.h>
#include <format>
#include <iterator>
#include "_ROBO/esp.h"
#include "_ROBO/log.h"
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
#include "_ROBO/_HOME/_CONTROL/_MQTT/processor.h"
#include "_ROBO/_HOME/_CONTROL/SMS.h"

const char* FIRMWARE_VERSION = "3.0.3";

static constexpr auto TAG{"CONTROL"};
static constexpr auto ESP_LOG_OFF{false};
static constexpr auto ESP_LOG_GPIO_OFF{true};
static constexpr auto DEBUG_DISPLAY_RANGE{false};
static constexpr auto APP_MAIN_DELAY_MILLIS{0};
#if CONFIG_IDF_TARGET_ESP32S2
static constexpr auto RESET_GPIO_NUM{GPIO_NUM_21};
static constexpr auto BEEPER_GPIO_NUM{GPIO_NUM_35};
static constexpr auto SIM800L_RST_GPIO_NUM{GPIO_NUM_18};
static constexpr auto SIM800L_UART_NUM{UART_NUM_0};
static constexpr auto SIM800L_TX_GPIO_NUM{GPIO_NUM_16};
static constexpr auto SIM800L_RX_GPIO_NUM{GPIO_NUM_33};
static constexpr auto I2C_SDA_GPIO_NUM{GPIO_NUM_37};
static constexpr auto I2C_SCL_GPIO_NUM{GPIO_NUM_39};
#else
static constexpr auto RESET_GPIO_NUM{GPIO_NUM_21};
static constexpr auto BEEPER_GPIO_NUM{GPIO_NUM_36};
static constexpr auto SIM800L_RST_GPIO_NUM{GPIO_NUM_18};
static constexpr auto SIM800L_UART_NUM{UART_NUM_0};
static constexpr auto SIM800L_TX_GPIO_NUM{GPIO_NUM_16};
static constexpr auto SIM800L_RX_GPIO_NUM{GPIO_NUM_35};
static constexpr auto I2C_SDA_GPIO_NUM{GPIO_NUM_44};
static constexpr auto I2C_SCL_GPIO_NUM{GPIO_NUM_43};
#endif
static constexpr auto SENSORS_UPDATE_INTERVAL_MILLIS{10000};
static constexpr auto TIMER_1_SECOND_INTERVAL_SECONDS{1};
static constexpr auto VOLTAGE_MEASURES_MINIMAL{10};
static constexpr ROBO_beeper::s_sequence::s_signal TEST_SIGNALS[]{{100, 100}, {200, 100}, {300, 1000}};
static constexpr ROBO_beeper::s_sequence TEST_SEQUENCE{std::size(TEST_SIGNALS), TEST_SIGNALS};
static constexpr ROBO_beeper::s_sequence::s_signal L_UP_SIGNALS[]{{100, 100}, {100, 100}, {100, 500}};
static constexpr ROBO_beeper::s_sequence L_UP_SEQUENCE{std::size(L_UP_SIGNALS), L_UP_SIGNALS};
static constexpr ROBO_beeper::s_sequence::s_signal L_UP_PARTIAL_SIGNALS[]{{700, 100}, {100, 100}};
static constexpr ROBO_beeper::s_sequence L_UP_PARTIAL_SEQUENCE{std::size(L_UP_PARTIAL_SIGNALS), L_UP_PARTIAL_SIGNALS};
static constexpr ROBO_beeper::s_sequence::s_signal L_DOWN_SIGNALS[]{{700, 300}};
static constexpr ROBO_beeper::s_sequence L_DOWN_SEQUENCE{std::size(L_DOWN_SIGNALS), L_DOWN_SIGNALS};
// TODO
static constexpr auto BEEPER_CHANGE_CONNECTION_INTERVAL_SECONDS{60};
static constexpr auto BEEPER_REPEATS_SHORT{3};
static constexpr auto BEEPER_REPEATS_LONG{10};

// BASE
static ROBO_NVS_SPIFFS BASE_NVS;
static CONTROL_settings BASE_settings(BASE_NVS);

// SYSTEM
static ROBO_IPS_240x240_I2C IPS_240x240(BASE_settings);
static ROBO_DS3231 SYSTEM_DS3231(BASE_settings);
static ROBO_AHT21 SYSTEM_AHT21(BASE_settings);
static ROBO_BMP280 SYSTEM_BMP280(BASE_settings);
static ROBO_SIM800L SYSTEM_SIM800L(BASE_settings, SIM800L_UART_NUM, SIM800L_TX_GPIO_NUM, SIM800L_RX_GPIO_NUM, SIM800L_RST_GPIO_NUM);
static ROBO_beeper SYSTEM_beeper(BASE_settings, BEEPER_GPIO_NUM);
static ROBO_SNTP_protocol SYSTEM_SNTP_protocol(BASE_settings);
ROBO_SNTP& SYSTEM_SNTP = ROBO_SNTP::instance(BASE_settings, SYSTEM_SNTP_protocol);
CONTROL_power_control& SYSTEM_power_control = CONTROL_power_control::instance(BASE_settings);
static CONTROL SYSTEM_control(SYSTEM_AHT21, SYSTEM_BMP280, SYSTEM_SIM800L, BASE_settings, SYSTEM_power_control);
static auto& SYSTEM_MQTT_topics = CONTROL_MQTT_topics::instance();
static auto& SYSTEM_MQTT_processor = CONTROL_MQTT_processor::instance(BASE_settings, SYSTEM_MQTT_topics, SYSTEM_control);
static CONTROL_SMS SYSTEM_SMS(BASE_settings, SYSTEM_control, SYSTEM_MQTT_processor);
CONTROL_CLI& SYSTEM_CLI = CONTROL_CLI::instance(BASE_settings, SYSTEM_control);
static ROBO_base_thread SYSTEM_timer_1_second;

// DISPLAY
namespace DISPLAY
{
	struct V
	{
		static constexpr auto VERY_LOW{180};
		static constexpr auto LOW{200};
		static constexpr auto HIGH{240};
		static constexpr auto VERY_HIGH{260};
		static constexpr auto RGB{200};
		static constexpr auto COLOR_VERY_LOW_VOLTAGE{RGBto565(RGB, 0, 0)};
		static constexpr auto COLOR_LOW_VOLTAGE{RGBto565(RGB, RGB, 0)};
		static constexpr auto COLOR_NORMAL_VOLTAGE{RGBto565(0, RGB, 0)};
		static constexpr auto COLOR_HIGH_VOLTAGE{RGBto565(RGB, RGB, 0)};
		static constexpr auto COLOR_VERY_HIGH_VOLTAGE{RGBto565(RGB, 0, 0)};
	};
}

static ROBO_DISPLAY_WIFI DISPLAY_WIFI(BASE_settings, IPS_240x240);
static ROBO_DISPLAY_MQTT DISPLAY_MQTT(BASE_settings, IPS_240x240, SYSTEM_MQTT_processor);
static ROBO_DISPLAY_SNTP DISPLAY_SNTP(BASE_settings, IPS_240x240, SYSTEM_SNTP);
static ROBO_DISPLAY_date_time DISPLAY_date_time(BASE_settings, IPS_240x240);
static ROBO_DISPLAY_GSM DISPLAY_GSM(BASE_settings, IPS_240x240, SYSTEM_SIM800L);
static ROBO_DISPLAY_parameter DISPLAY_Ti(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 156,
			.m_position_Y = 64,
			.m_color = ROBO_IPS_240x240::COLOR_MAIN_DARK,
			.m_length = 2,
			.m_text = "T "
		},
		.m_value
		{
			.m_color = ROBO_IPS_240x240::COLOR_MAIN_DARK,
			.m_length = 5
		}
	}
);
static ROBO_DISPLAY_parameter DISPLAY_Hi(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 156,
			.m_position_Y = 80,
			.m_color = ROBO_IPS_240x240::COLOR_MAIN_DARK,
			.m_length = 2,
			.m_text = "H "
		},
		.m_value
		{
			.m_color = ROBO_IPS_240x240::COLOR_MAIN_DARK,
			.m_length = 5
		}
	}
);
static ROBO_DISPLAY_parameter DISPLAY_To(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 156,
			.m_position_Y = 32,
			.m_color = ROBO_IPS_240x240::COLOR_MAIN_LIGHT,
			.m_length = 2,
			.m_text = "T "
		},
		.m_value
		{
			.m_color = ROBO_IPS_240x240::COLOR_MAIN_LIGHT,
			.m_length = 5
		}
	}
);
static ROBO_DISPLAY_parameter DISPLAY_Ho(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 156,
			.m_position_Y = 48,
			.m_color = ROBO_IPS_240x240::COLOR_MAIN_LIGHT,
			.m_length = 2,
			.m_text = "H "
		},
		.m_value
		{
			.m_color = ROBO_IPS_240x240::COLOR_MAIN_LIGHT,
			.m_length = 5
		}
	}
);
static ROBO_DISPLAY_parameter DISPLAY_P(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 156,
			.m_position_Y = 96,
			.m_color = ROBO_IPS_240x240::COLOR_MAIN_DARK,
			.m_length = 2,
			.m_text = "P "
		},
		.m_value
		{
			.m_color = ROBO_IPS_240x240::COLOR_MAIN_DARK,
			.m_length = 5
		}
	}
);
static ROBO_DISPLAY_parameter DISPLAY_header_L(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 18,
			.m_position_Y = 120,
			.m_font_scale = 3,
			.m_length = 1,
			.m_text = "L"
		}
	}
);
static ROBO_DISPLAY_parameter DISPLAY_header_S_L(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 57,
			.m_position_Y = 124,
			.m_font_scale = 2,
			.m_color = ROBO_IPS_240x240::COLOR_MAIN,
			.m_length = 3,
			.m_text = "<<<"
		},
		.m_visible = false
	}
);
static ROBO_DISPLAY_parameter DISPLAY_header_S(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 93,
			.m_position_Y = 120,
			.m_font_scale = 3,
			.m_color = HOME::DISPLAY::S_CONNECTION::COLORS::UNKNOWN,
			.m_length = 3,
			.m_text = HOME::DISPLAY::S_CONNECTION::HEADERS::UNKNOWN
		}
	}
);
static ROBO_DISPLAY_parameter DISPLAY_header_S_G(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 147,
			.m_position_Y = 124,
			.m_font_scale = 2,
			.m_color = ROBO_IPS_240x240::COLOR_MAIN,
			.m_length = 3,
			.m_text = ">>>"
		},
		.m_visible = false
	}
);
static ROBO_DISPLAY_parameter DISPLAY_header_G(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 204,
			.m_position_Y = 120,
			.m_font_scale = 3,
			.m_length = 1,
			.m_text = "G"
		}
	}
);
static ROBO_DISPLAY_parameter DISPLAY_L1(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 0,
			.m_position_Y = 152
		},
		.m_value
		{
			.m_font_scale = 3,
			.m_length = 3
		}
	}
);
static ROBO_DISPLAY_parameter DISPLAY_L2(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 0,
			.m_position_Y = 184
		},
		.m_value
		{
			.m_font_scale = 3,
			.m_length = 3
		}
	}
);
static ROBO_DISPLAY_parameter DISPLAY_L3(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 0,
			.m_position_Y = 216
		},
		.m_value
		{
			.m_font_scale = 3,
			.m_length = 3
		}
	}
);
static ROBO_DISPLAY_parameter DISPLAY_G(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 186,
			.m_position_Y = 152
		},
		.m_value
		{
			.m_font_scale = 3,
			.m_length = 3
		}
	}
);
static ROBO_DISPLAY_parameter DISPLAY_S1(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 93,
			.m_position_Y = 152
		},
		.m_value
		{
			.m_font_scale = 3,
			.m_color = ROBO_IPS_240x240::COLOR_MAIN_DARK,
			.m_length = 3
		}
	}
);
static ROBO_DISPLAY_parameter DISPLAY_S2(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 93,
			.m_position_Y = 184
		},
		.m_value
		{
			.m_font_scale = 3,
			.m_color = ROBO_IPS_240x240::COLOR_MAIN_DARK,
			.m_length = 3
		}
	}
);
static ROBO_DISPLAY_parameter DISPLAY_S3(BASE_settings, IPS_240x240,
	{
		.m_header
		{
			.m_position_X = 93,
			.m_position_Y = 216
		},
		.m_value
		{
			.m_font_scale = 3,
			.m_color = ROBO_IPS_240x240::COLOR_MAIN_DARK,
			.m_length = 3
		}
	}
);

static constexpr auto AUXILARY_TASK_NAME{"auxilary"};
static constexpr auto AUXILARY_STACK_SIZE{2048};
static TaskHandle_t auxilary_task_handle{};
static StackType_t* auxilary_stack{};
static StaticTask_t auxilary_static_task{};

static void auxilary(void* args)
{
	while (true)
	{
		CONTROL_voltage_measure::process();
		SYSTEM_beeper.process();
	}
}

extern "C" void app_main()
{
	// BASE
	ROBO_GPIO::initialize();
	ROBO_GPIO::set_input_pullup(RESET_GPIO_NUM);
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
	int voltage_measures = 0;
	ROBO_timer_optional_t last_change_connection_seconds = std::nullopt;
	std::optional<CONTROL::e_S_connection_states> last_S_connection;
	if (const esp_err_t err = SYSTEM_DS3231.initialize(); err != ESP_OK)
	{
		ESP_LOGW(TAG, "DS3231 init failed: %s", esp_err_to_name(err));
	}
	SYSTEM_AHT21.initialize();
	SYSTEM_AHT21.set_interval_millis(SENSORS_UPDATE_INTERVAL_MILLIS);
	SYSTEM_BMP280.initialize();
	SYSTEM_BMP280.set_interval_millis(SENSORS_UPDATE_INTERVAL_MILLIS);
	SYSTEM_SIM800L.initialize();
	SYSTEM_beeper.initialize();
	SYSTEM_beeper.set_frequency(BASE_settings.beeper_frequency());
	SYSTEM_beeper.set_disabled(BASE_settings.beeper_disabled());
	ROBO_WIFI::connect(BASE_settings.WIFI_SSID(), BASE_settings.WIFI_password(), BASE_settings.device_name());
	SYSTEM_SNTP.initialize();
	SYSTEM_power_control.initialize();
	SYSTEM_MQTT_topics.set_SITE_UNIT(BASE_settings.MQTT_site(), BASE_settings.MQTT_unit());
	ROBO_ERROR_CHECK(SYSTEM_MQTT_processor.initialize());
	SYSTEM_CLI.initialize();
	SYSTEM_timer_1_second.set_interval_seconds(TIMER_1_SECOND_INTERVAL_SECONDS);
	SYSTEM_timer_1_second.set_as_timer();

	// AUXILARY
	ROBO_ERROR_CHECK(CONTROL_voltage_measure::initialize());
	auxilary_stack = static_cast<StackType_t*>(heap_caps_malloc_prefer(AUXILARY_STACK_SIZE * sizeof(StackType_t), 2, MALLOC_CAP_DEFAULT | MALLOC_CAP_SPIRAM, MALLOC_CAP_DEFAULT | MALLOC_CAP_INTERNAL));
	ROBO_ERROR_CHECK(auxilary_stack != nullptr ? ESP_OK : ESP_ERR_NO_MEM);
#if CONFIG_IDF_TARGET_ESP32S2
	auxilary_task_handle = xTaskCreateStatic(auxilary, AUXILARY_TASK_NAME, AUXILARY_STACK_SIZE, NULL, uxTaskPriorityGet(NULL), auxilary_stack, &auxilary_static_task);
#else
	auxilary_task_handle = xTaskCreateStaticPinnedToCore(auxilary, AUXILARY_TASK_NAME, AUXILARY_STACK_SIZE, NULL, uxTaskPriorityGet(NULL), auxilary_stack, &auxilary_static_task, 1);
#endif
	ROBO_ERROR_CHECK(auxilary_task_handle != nullptr ? ESP_OK : ESP_FAIL);

	// DISPLAY
	if (const esp_err_t err = IPS_240x240.initialize(); err != ESP_OK)
	{
		ESP_LOGW(TAG, "IPS_240x240 init failed: %s", esp_err_to_name(err));
	}
	IPS_240x240.set_striked_out_color(ROBO_IPS_240x240::COLOR_RED);
	DISPLAY_WIFI.initialize();
	DISPLAY_GSM.initialize();
	DISPLAY_MQTT.initialize();
	DISPLAY_SNTP.initialize();
	DISPLAY_date_time.initialize();
	IPS_240x240.set_mode(BASE_settings.display_mode());
	IPS_240x240.set_detect_range(BASE_settings.display_detect_range());
	IPS_240x240.set_delay(BASE_settings.display_delay());

	// LOG
	if (ESP_LOG_GPIO_OFF)
	{
		esp_log_level_set("gpio", ESP_LOG_NONE);
	}
	if (ESP_LOG_OFF)
	{
		esp_log_level_set("*", ESP_LOG_NONE);
	}

	// MAIN LOOP
	for (;;)
	{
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
		SYSTEM_AHT21.process();
		SYSTEM_BMP280.process();
		SYSTEM_SIM800L.process();
		SYSTEM_SNTP.process();
		SYSTEM_power_control.process();
		SYSTEM_MQTT_processor.set_range(IPS_240x240.online() ? uint16_optional_t{IPS_240x240.range()} : std::nullopt);
		SYSTEM_MQTT_processor.process();
		SYSTEM_CLI.process();
		SYSTEM_timer_1_second.process();

		// ACTIONS
		if (CONTROL_CLI::s_actions::beeper_test.is_set_reset())
		{
			SYSTEM_beeper.set_sequence(&TEST_SEQUENCE, BEEPER_REPEATS_SHORT);
		}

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
		if (CONTROL_settings::s_fields::beeper_frequency.is_set_reset())
		{
			SYSTEM_beeper.set_frequency(BASE_settings.beeper_frequency());
		}
		if (CONTROL_settings::s_fields::beeper_disabled.is_set_reset())
		{
			SYSTEM_beeper.set_disabled(BASE_settings.beeper_disabled());
		}

		// EVENTS
		if (SYSTEM_timer_1_second.ready())
		{
			HOME_MQTT_processor::s_publish::range.set();
			CONTROL_MQTT_processor::s_publish::S_connection.set();
			CONTROL_MQTT_processor::s_publish::gsm.set();
			if (VOLTAGE_MEASURES_MINIMAL == voltage_measures)
			{
				CONTROL_MQTT_processor::s_publish::voltage.set();
			}
			const auto V_color = [](const int V)
			{
				if (V < DISPLAY::V::VERY_LOW)
				{
					return DISPLAY::V::COLOR_VERY_LOW_VOLTAGE;
				}
				if (V < DISPLAY::V::LOW)
				{
					return DISPLAY::V::COLOR_LOW_VOLTAGE;
				}
				if (V > DISPLAY::V::VERY_HIGH)
				{
					return DISPLAY::V::COLOR_VERY_HIGH_VOLTAGE;
				}
				if (V > DISPLAY::V::HIGH)
				{
					return DISPLAY::V::COLOR_HIGH_VOLTAGE;
				}
				return DISPLAY::V::COLOR_NORMAL_VOLTAGE;
			};
			const auto V_text = [](const int V) -> string_optional_t
			{
				if (V <= 0 || V > 999)
				{
					return std::nullopt;
				}
				return std::format("{:3d}", V);
			};
			int V{};
			// L1
			V = SYSTEM_control.voltage(CONTROL::ADC_CHANNELS::L1);
			DISPLAY_L1.set_value_color(V_color(V));
			DISPLAY_L1.set_value(V_text(V));
			// L2
			V = SYSTEM_control.voltage(CONTROL::ADC_CHANNELS::L2);
			DISPLAY_L2.set_value_color(V_color(V));
			DISPLAY_L2.set_value(V_text(V));
			// L3
			V = SYSTEM_control.voltage(CONTROL::ADC_CHANNELS::L3);
			DISPLAY_L3.set_value_color(V_color(V));
			DISPLAY_L3.set_value(V_text(V));
			// G
			V = SYSTEM_control.voltage(CONTROL::ADC_CHANNELS::G);
			DISPLAY_G.set_value_color(V_color(V));
			DISPLAY_G.set_value(V_text(V));
			// S1
			V = SYSTEM_control.voltage(CONTROL::ADC_CHANNELS::S1);
			DISPLAY_S1.set_value(V_text(V));
			// S2
			V = SYSTEM_control.voltage(CONTROL::ADC_CHANNELS::S2);
			DISPLAY_S2.set_value(V_text(V));
			// S3
			V = SYSTEM_control.voltage(CONTROL::ADC_CHANNELS::S3);
			DISPLAY_S3.set_value(V_text(V));
			const float_optional_t To = SYSTEM_MQTT_processor.WST_temperature();
			DISPLAY_To.set_value(To ? string_optional_t(std::string(To < 0.0f ? "-" : (0.0f == To) ? " " : "+") + std::format("{:4.1f}", std::abs(*To))) : std::nullopt);
			const float_optional_t Ho = SYSTEM_MQTT_processor.WST_humidity();
			DISPLAY_Ho.set_value(Ho ? string_optional_t(std::format("{:5.1f}", std::abs(*Ho))) : std::nullopt);
		}
		if (ROBO_SNTP::s_flags::time_updated.is_set_reset())
		{
			if (const esp_err_t err = SYSTEM_DS3231.update(); err != ESP_OK)
			{
				ESP_LOGW(TAG, "DS3231 update failed: %s", esp_err_to_name(err));
			}
		}
		if (SYSTEM_AHT21.ready())
		{
			const float_optional_t Ti = SYSTEM_AHT21.temperature();
			DISPLAY_Ti.set_value(Ti ? string_optional_t(std::string(Ti < 0.0 ? "-" : (0.0 == Ti) ? " " : "+") + std::format("{:4.1f}", std::abs(*Ti))) : std::nullopt);
			HOME_MQTT_processor::s_publish::temperature.set();
			const float_optional_t Hi = SYSTEM_AHT21.humidity();
			DISPLAY_Hi.set_value(Hi ? string_optional_t(std::format("{:5.1f}", std::abs(*Hi))) : std::nullopt);
			HOME_MQTT_processor::s_publish::humidity.set();
		}
		if (SYSTEM_BMP280.ready())
		{
			const float_optional_t P = SYSTEM_BMP280.pressure_mmHg();
			DISPLAY_P.set_value(P ? string_optional_t(std::format("{:5.1f}", std::abs(*P))) : std::nullopt);
			HOME_MQTT_processor::s_publish::pressure.set();
		}
		if (SYSTEM_power_control.ready())
		{
			if (voltage_measures < VOLTAGE_MEASURES_MINIMAL)
			{
				++voltage_measures;
			}
			else
			{
				SYSTEM_control.set_measure_results();
			}
		}
		SYSTEM_SMS.process();
		if (SYSTEM_control.L_state_changed())
		{
			const int repeats = CONTROL::e_L_states::POWER_ON == SYSTEM_control.L_state_previous() ? BEEPER_REPEATS_SHORT : BEEPER_REPEATS_LONG;
			switch (SYSTEM_control.L_state())
			{
				case CONTROL::e_L_states::POWER_ON:
					{
						break;
					}
				case CONTROL::e_L_states::UP_1_2_3:
					{
						ROBO_log::write("LINE all phases up");
						SYSTEM_beeper.set_sequence(&L_UP_SEQUENCE, repeats);
						break;
					}
				case CONTROL::e_L_states::UP_1:
				case CONTROL::e_L_states::UP_2:
				case CONTROL::e_L_states::UP_3:
				case CONTROL::e_L_states::UP_1_2:
				case CONTROL::e_L_states::UP_1_3:
				case CONTROL::e_L_states::UP_2_3:
					{
						ROBO_log::write("LINE partial", ROBO_log::e_level::WARNING);
						SYSTEM_beeper.set_sequence(&L_UP_PARTIAL_SEQUENCE, repeats);
						break;
					}
				case CONTROL::e_L_states::DOWN:
					{
						ROBO_log::write("LINE down", ROBO_log::e_level::WARNING);
						SYSTEM_beeper.set_sequence(&L_DOWN_SEQUENCE, repeats);
						break;
					}
			}
		}
		switch (SYSTEM_control.L_state())
		{
				case CONTROL::e_L_states::UP_1:
				case CONTROL::e_L_states::UP_2:
				case CONTROL::e_L_states::UP_3:
				case CONTROL::e_L_states::UP_1_2:
				case CONTROL::e_L_states::UP_1_3:
				case CONTROL::e_L_states::UP_2_3:
				case CONTROL::e_L_states::UP_1_2_3:
					{
						if (SYSTEM_control.S_connection() != CONTROL::e_S_connection_states::LINE)
						{
							const auto current_seconds = ROBO_timer::seconds();
							if (std::nullopt == last_change_connection_seconds)
							{
								last_change_connection_seconds = current_seconds;
							}
							else
							{
								if (ROBO_timer::exceeded(current_seconds, *last_change_connection_seconds, BEEPER_CHANGE_CONNECTION_INTERVAL_SECONDS))
								{
									last_change_connection_seconds = current_seconds;
									SYSTEM_beeper.set_sequence(&L_UP_SEQUENCE, BEEPER_REPEATS_LONG);
								}
							}
						}
						else
						{
							last_change_connection_seconds = std::nullopt;
						}
						break;
					}
				case CONTROL::e_L_states::POWER_ON:
				case CONTROL::e_L_states::DOWN:
					{
						last_change_connection_seconds = std::nullopt;
						break;
					}
		}
		const auto S_connection = SYSTEM_control.S_connection();
		if (last_S_connection != S_connection)
		{
			last_S_connection = S_connection;
			switch (S_connection)
			{
				case CONTROL::e_S_connection_states::UNKNOWN:
					{
						ROBO_log::write("Power source: UNKNOWN", ROBO_log::e_level::WARNING);
						DISPLAY_header_S.set_header_color(HOME::DISPLAY::S_CONNECTION::COLORS::UNKNOWN);
						DISPLAY_header_S.set_header(HOME::DISPLAY::S_CONNECTION::HEADERS::UNKNOWN);
						DISPLAY_header_S_L.set_visible(false);
						DISPLAY_header_S_G.set_visible(false);
						break;
					}
				case CONTROL::e_S_connection_states::LINE:
					{
						ROBO_log::write("Power source: LINE");
						DISPLAY_header_S.set_header_color(HOME::DISPLAY::S_CONNECTION::COLORS::LINE);
						DISPLAY_header_S.set_header(HOME::DISPLAY::S_CONNECTION::HEADERS::LINE);
						DISPLAY_header_S_L.set_visible();
						DISPLAY_header_S_G.set_visible(false);
						break;
					}
				case CONTROL::e_S_connection_states::GENERATOR:
					{
						ROBO_log::write("Power source: GENERATOR");
						DISPLAY_header_S.set_header_color(HOME::DISPLAY::S_CONNECTION::COLORS::GENERATOR);
						DISPLAY_header_S.set_header(HOME::DISPLAY::S_CONNECTION::HEADERS::GENERATOR);
						DISPLAY_header_S_L.set_visible(false);
						DISPLAY_header_S_G.set_visible();
						break;
					}
			}
		}
		if (ROBO_flags::restart.is_set_reset())
		{
			esp_restart();
		}

		// DISPLAY
		IPS_240x240.process();
		DISPLAY_WIFI.process();
		DISPLAY_GSM.process();
		DISPLAY_MQTT.process();
		DISPLAY_SNTP.process();
		DISPLAY_date_time.process();
		DISPLAY_Ti.process();
		DISPLAY_Hi.process();
		DISPLAY_To.process();
		DISPLAY_Ho.process();
		DISPLAY_P.process();
		DISPLAY_header_L.process();
		DISPLAY_header_G.process();
		DISPLAY_header_S_L.process();
		DISPLAY_header_S.process();
		DISPLAY_header_S_G.process();
		DISPLAY_L1.process();
		DISPLAY_L2.process();
		DISPLAY_L3.process();
		DISPLAY_G.process();
		DISPLAY_S1.process();
		DISPLAY_S2.process();
		DISPLAY_S3.process();

		// DUBUG #0: display range
		if (DEBUG_DISPLAY_RANGE && IPS_240x240.range_changed())
		{
			ROBO_debug::set(0, std::to_string(IPS_240x240.range()));
		}

		// DEBUG: loop micros
		ROBO_debug::set_loop_micros();

		// DELAY
		vTaskDelay(std::max<TickType_t>(1, pdMS_TO_TICKS(APP_MAIN_DELAY_MILLIS)));
	}
}
