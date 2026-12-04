#pragma once

#include "thread.h"
#include "button.h"

class ROOM_buttons: public ROOM_thread
{
	private:
		static constexpr auto TAG = "ROBO_buttons";
		struct GPIO
		{
			static constexpr gpio_num_t L1 = GPIO_NUM_35;
			static constexpr gpio_num_t L2 = GPIO_NUM_34;
			static constexpr gpio_num_t L3 = GPIO_NUM_39;
			static constexpr gpio_num_t L4 = GPIO_NUM_36;
		};
		struct BITS
		{
			static constexpr EventBits_t L1 = BIT1;
			static constexpr EventBits_t L2 = BIT2;
			static constexpr EventBits_t L3 = BIT3;
			static constexpr EventBits_t L4 = BIT4;
		};
		static EventGroupHandle_t EventGroupHandle_;
		static ROOM_button L1_;
		static ROOM_button L2_;
		static ROOM_button L3_;
		static ROOM_button L4_;
		static ROBO_timer::tick_t lights_12_millis_;
		static ROBO_timer::tick_t lights_23_millis_;
		static ROBO_timer::tick_t lights_34_millis_;
		void process_lights(const uint8_t mode, const ROBO_timer::tick_t current_millis, ROBO_timer::tick_t& lights_millis, const uint8_t light_1);
	public:
		static void IRAM_ATTR ISR();
		esp_err_t initialize() override;
		void process_raw() override;
		ROOM_buttons(ROOM_settings& settings):
			ROOM_thread(settings)
		{}
};
