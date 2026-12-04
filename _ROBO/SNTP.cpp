#include "std.h"
#include "SNTP.h"
#include "flags.h"
#include "WIFI.h"

ROBO_flag ROBO_SNTP::s_flags::time_request;
ROBO_flag ROBO_SNTP::s_flags::time_updated;

esp_err_t ROBO_SNTP::initialize()
{
	m_SNTP_protocol.start();
	s_flags::time_request.set();
	return ESP_OK;
}

void ROBO_SNTP::process_raw()
{
	if (ROBO_WIFI_device::connected())
	{
		const ROBO_timer::tick_t current_millis = ROBO_timer::millis();
		switch (m_SNTP_protocol.get_state())
		{
			case ROBO_SNTP_protocol::e_states::NONE:
				{
					if (s_flags::time_request.is_set_reset())
					{
						m_next_request_interval_millis = 0;
					}
					if (m_last_request_millis == 0 || ROBO_timer::exceeded(current_millis, m_last_request_millis, m_next_request_interval_millis))
					{
						set_state(e_states::PROCESSING);
						m_SNTP_protocol.request(m_secondary ? m_settings.NTP_secondary_host() : m_settings.NTP_host());
						m_secondary = !m_secondary;
					}
				}
				break;
			case ROBO_SNTP_protocol::e_states::SUCCESS:
				{
					s_flags::time_updated.set();
					set_state(e_states::NONE);
					m_SNTP_protocol.clear();
					m_last_request_millis = current_millis;
					m_next_request_interval_millis = m_settings.NTP_request_interval() * MILLIS_IN_SECOND;
					break;
				}
			case ROBO_SNTP_protocol::e_states::TIMEOUT:
			case ROBO_SNTP_protocol::e_states::ERROR:
				{
					set_state(e_states::FAILED);
					m_SNTP_protocol.clear();
					m_last_request_millis = current_millis;
					m_next_request_interval_millis = m_settings.NTP_retry_interval() * MILLIS_IN_SECOND;
					break;
				}
			case ROBO_SNTP_protocol::e_states::RESOLVING:
			case ROBO_SNTP_protocol::e_states::WAITING:
				{
					m_SNTP_protocol.process();
					break;
				}
		}
	}
}
