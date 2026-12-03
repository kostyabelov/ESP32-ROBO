#include "std.h"
#include "SNTP.h"
#include "flags.h"
#include "WIFI.h"

ROBO_flag ROBO_SNTP::__flags::time_request;
ROBO_flag ROBO_SNTP::__flags::time_updated;

esp_err_t ROBO_SNTP::initialize()
{
	_SNTP_protocol.start();
	__flags::time_request.set();
	return ESP_OK;
}

void ROBO_SNTP::process_raw()
{
	if (ROBO_WIFI_device::connected())
	{
		const ROBO_timer::tick_t current_millis = ROBO_timer::millis();
		switch (_SNTP_protocol.get_state())
		{
			case ROBO_SNTP_protocol::__states::none:
				{
					if (__flags::time_request.is_set_reset())
					{
						_next_request_interval_millis = 0;
					}
					if (_last_request_millis == 0 || ROBO_timer::exceeded(current_millis, _last_request_millis, _next_request_interval_millis))
					{
						set_state(__states::processing);
						_SNTP_protocol.request(_secondary ? _settings.NTP_secondary_host() : _settings.NTP_host());
						_secondary = !_secondary;
					}
				}
				break;
			case ROBO_SNTP_protocol::__states::success:
				{
					__flags::time_updated.set();
					set_state(__states::none);
					_SNTP_protocol.clear();
					_last_request_millis = current_millis;
					_next_request_interval_millis = _settings.NTP_request_interval() * __millis_in_second;
					break;
				}
			case ROBO_SNTP_protocol::__states::timeout:
			case ROBO_SNTP_protocol::__states::error:
				{
					set_state(__states::failed);
					_SNTP_protocol.clear();
					_last_request_millis = current_millis;
					_next_request_interval_millis = _settings.NTP_retry_interval() * __millis_in_second;
					break;
				}
			case ROBO_SNTP_protocol::__states::resolving:
			case ROBO_SNTP_protocol::__states::waiting:
				{
					_SNTP_protocol.process();
					break;
				}
		}
	}
}
