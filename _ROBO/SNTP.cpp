#include "std.h"
#include "SNTP.h"
#include "flags.h"
#include "WIFI.h"

ROBO_flag ROBO_SNTP::__flags::time_request;
ROBO_flag ROBO_SNTP::__flags::time_updated;

esp_err_t ROBO_SNTP::initialize()
{
	SNTP_protocol_.start();
	__flags::time_request.set();
	return ESP_OK;
}

void ROBO_SNTP::process_raw()
{
	if (ROBO_WIFI_device::connected())
	{
		const ROBO_timer::tick_t current_millis = ROBO_timer::millis();
		switch (SNTP_protocol_.get_state())
		{
			case ROBO_SNTP_protocol::__states::NONE:
				{
					if (__flags::time_request.is_set_reset())
					{
						next_request_interval_millis_ = 0;
					}
					if (last_request_millis_ == 0 || ROBO_timer::exceeded(current_millis, last_request_millis_, next_request_interval_millis_))
					{
						set_state(__states::PROCESSING);
						SNTP_protocol_.request(secondary_ ? settings_.NTP_secondary_host() : settings_.NTP_host());
						secondary_ = !secondary_;
					}
				}
				break;
			case ROBO_SNTP_protocol::__states::SUCCESS:
				{
					__flags::time_updated.set();
					set_state(__states::NONE);
					SNTP_protocol_.clear();
					last_request_millis_ = current_millis;
					next_request_interval_millis_ = settings_.NTP_request_interval() * MILLIS_IN_SECOND;
					break;
				}
			case ROBO_SNTP_protocol::__states::TIMEOUT:
			case ROBO_SNTP_protocol::__states::ERROR:
				{
					set_state(__states::FAILED);
					SNTP_protocol_.clear();
					last_request_millis_ = current_millis;
					next_request_interval_millis_ = settings_.NTP_retry_interval() * MILLIS_IN_SECOND;
					break;
				}
			case ROBO_SNTP_protocol::__states::RESOLVING:
			case ROBO_SNTP_protocol::__states::WAITING:
				{
					SNTP_protocol_.process();
					break;
				}
		}
	}
}
