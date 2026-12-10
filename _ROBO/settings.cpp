#include "settings.h"
#include <algorithm>
#include "flags.h"
#include <cstring>
#include "log.h"

void ROBO_settings::set_changed(const bool changed)
{
	if (changed)
	{
		ROBO_flags::settings_changed.set();
	}
}

void ROBO_settings::set_changed(const bool changed, ROBO_flag& flag)
{
	if (changed)
	{
		ROBO_flags::settings_changed.set();
		flag.set();
	}
}

bool ROBO_settings::toggle(const int state, const bool current)
{
	if (TOGGLE == state)
	{
		return !current;
	}
	else
	{
		return state != 0;
	}
}

void ROBO_settings::zero_strncpy(const std::string& source, char* destination, const uint32_t size)
{
	if (destination == nullptr || size == 0)
	{
		return;
	}
	memset(destination, 0, size);
	strncpy(destination, source.c_str(), size - 1);
}

void ROBO_settings::correct_data()
{
	correct_device_name();
	correct_WIFI_SSID();
	correct_WIFI_password();
	correct_update_host();
	correct_update_port();
	correct_update_binary();
	correct_MQTT_host();
	correct_MQTT_port();
	correct_NTP_host();
	correct_NTP_secondary_host();
	correct_NTP_request_interval();
	correct_NTP_retry_interval();
	correct_TZ();
}

void ROBO_settings::correct_device_name()
{
	if ('\0' == m_data.m_device_name[0])
	{
		zero_strncpy(s_data::DEFAULTS::DEVICE_NAME, m_data.m_device_name, s_data::SIZES::DEVICE_NAME);
	}
}

void ROBO_settings::correct_WIFI_SSID()
{
	if ('\0' == m_data.m_WIFI_SSID[0])
	{
		zero_strncpy(s_data::DEFAULTS::WIFI_SSID, m_data.m_WIFI_SSID, s_data::SIZES::WIFI_SSID);
	}
}

void ROBO_settings::correct_WIFI_password()
{
	if ('\0' == m_data.m_WIFI_password[0])
	{
		zero_strncpy(s_data::DEFAULTS::WIFI_PASSWORD, m_data.m_WIFI_password, s_data::SIZES::WIFI_PASSWORD);
	}
}

void ROBO_settings::correct_update_host()
{
	if ('\0' == m_data.m_update_host[0])
	{
		zero_strncpy(s_data::DEFAULTS::UPDATE_HOST, m_data.m_update_host, s_data::SIZES::UPDATE_HOST);
	}
}

void ROBO_settings::correct_update_port()
{
	if (0 == m_data.m_update_port)
	{
		m_data.m_update_port = s_data::DEFAULTS::UPDATE_PORT;
	}
}

void ROBO_settings::correct_update_binary()
{
	if ('\0' == m_data.m_update_binary[0])
	{
		zero_strncpy(s_data::DEFAULTS::UPDATE_BINARY, m_data.m_update_binary, s_data::SIZES::UPDATE_BINARY);
	}
}

void ROBO_settings::correct_MQTT_host()
{
	if ('\0' == m_data.m_MQTT_host[0])
	{
		zero_strncpy(s_data::DEFAULTS::MQTT_HOST, m_data.m_MQTT_host, s_data::SIZES::MQTT_HOST);
	}
}

void ROBO_settings::correct_MQTT_port()
{
	if (0 == m_data.m_MQTT_port)
	{
		m_data.m_MQTT_port = s_data::DEFAULTS::MQTT_PORT;
	}
}

void ROBO_settings::correct_NTP_host()
{
	if ('\0' == m_data.m_NTP_host[0])
	{
		zero_strncpy(s_data::DEFAULTS::NTP_HOST, m_data.m_NTP_host, s_data::SIZES::NTP_HOST);
	}
}

void ROBO_settings::correct_NTP_secondary_host()
{
	if ('\0' == m_data.m_NTP_secondary_host[0])
	{
		zero_strncpy(s_data::DEFAULTS::NTP_SECONDARY_HOST, m_data.m_NTP_secondary_host, s_data::SIZES::NTP_HOST);
	}
}

void ROBO_settings::correct_NTP_request_interval()
{
	if (0 == m_data.m_NTP_request_interval)
	{
		m_data.m_NTP_request_interval = NTP::DEFAULT_REQUEST_INTERVAL;
		return;
	}
	m_data.m_NTP_request_interval = std::min(m_data.m_NTP_request_interval, NTP::MAXIMAL_REQUEST_INTERVAL);
}

void ROBO_settings::correct_NTP_retry_interval()
{
	m_data.m_NTP_retry_interval = std::clamp(
		m_data.m_NTP_retry_interval, NTP::MINIMAL_RETRY_INTERVAL, NTP::MAXIMAL_RETRY_INTERVAL);
}

void ROBO_settings::correct_TZ()
{
	if ('\0' == m_data.m_TZ[0])
	{
		zero_strncpy(s_data::DEFAULTS::TZ, m_data.m_TZ, s_data::SIZES::TZ);
	}
}

std::string ROBO_settings::device_name()
{
	return m_data.m_device_name;
}

void ROBO_settings::set_device_name(const std::string& device_name)
{
	const std::string last = m_data.m_device_name;
	zero_strncpy(device_name, m_data.m_device_name, s_data::SIZES::DEVICE_NAME);
	correct_device_name();
	set_changed(last != m_data.m_device_name);
}

std::string ROBO_settings::device_password()
{
	return m_data.m_device_password;
}

void ROBO_settings::set_device_password(const std::string& device_password)
{
	const std::string last = m_data.m_device_password;
	zero_strncpy(device_password, m_data.m_device_password, s_data::SIZES::DEVICE_PASSWORD);
	set_changed(last != m_data.m_device_password);
}

std::string ROBO_settings::WIFI_SSID()
{
	return m_data.m_WIFI_SSID;
}

void ROBO_settings::set_WIFI_SSID(const std::string& WIFI_SSID)
{
	const std::string last = m_data.m_WIFI_SSID;
	zero_strncpy(WIFI_SSID, m_data.m_WIFI_SSID, s_data::SIZES::WIFI_SSID);
	correct_WIFI_SSID();
	set_changed(last != m_data.m_WIFI_SSID);
}

std::string ROBO_settings::WIFI_password()
{
	return m_data.m_WIFI_password;
}

void ROBO_settings::set_WIFI_password(const std::string& WIFI_password)
{
	const std::string last = m_data.m_WIFI_password;
	zero_strncpy(WIFI_password, m_data.m_WIFI_password, s_data::SIZES::WIFI_PASSWORD);
	correct_WIFI_password();
	set_changed(last != m_data.m_WIFI_password);
}

std::string ROBO_settings::update_host()
{
	return m_data.m_update_host;
}

void ROBO_settings::set_update_host(const std::string& update_host)
{
	const std::string last = m_data.m_update_host;
	zero_strncpy(update_host, m_data.m_update_host, s_data::SIZES::UPDATE_HOST);
	set_changed(last != m_data.m_update_host);
}

uint16_t ROBO_settings::update_port()
{
	return m_data.m_update_port;
}

void ROBO_settings::set_update_port(const uint16_t update_port)
{
	const uint16_t last = m_data.m_update_port;
	m_data.m_update_port = update_port;
	correct_update_port();
	set_changed(last != m_data.m_update_port);
}

std::string ROBO_settings::update_binary()
{
	return m_data.m_update_binary;
}

void ROBO_settings::set_update_binary(const std::string& update_binary)
{
	const std::string last = m_data.m_update_binary;
	zero_strncpy(update_binary, m_data.m_update_binary, s_data::SIZES::UPDATE_BINARY);
	set_changed(last != m_data.m_update_binary);
}

const char* ROBO_settings::MQTT_host()
{
	return m_data.m_MQTT_host;
}

void ROBO_settings::set_MQTT_host(const std::string& MQTT_host)
{
	const std::string last = m_data.m_MQTT_host;
	zero_strncpy(MQTT_host, m_data.m_MQTT_host, s_data::SIZES::MQTT_HOST);
	correct_MQTT_host();
	set_changed(last != m_data.m_MQTT_host);
}

uint16_t ROBO_settings::MQTT_port()
{
	return m_data.m_MQTT_port;
}

void ROBO_settings::set_MQTT_port(const uint16_t MQTT_port)
{
	const uint16_t last = m_data.m_MQTT_port;
	m_data.m_MQTT_port = MQTT_port;
	correct_MQTT_port();
	set_changed(last != m_data.m_MQTT_port);
}

const char* ROBO_settings::MQTT_login()
{
	return m_data.m_MQTT_login;
}

void ROBO_settings::set_MQTT_login(const std::string& MQTT_login)
{
	const std::string last = m_data.m_MQTT_login;
	zero_strncpy(MQTT_login, m_data.m_MQTT_login, s_data::SIZES::MQTT_LOGIN);
	set_changed(last != m_data.m_MQTT_login);
}

const char* ROBO_settings::MQTT_password()
{
	return m_data.m_MQTT_password;
}

void ROBO_settings::set_MQTT_password(const std::string& MQTT_password)
{
	const std::string last = m_data.m_MQTT_password;
	zero_strncpy(MQTT_password, m_data.m_MQTT_password, s_data::SIZES::MQTT_PASSWORD);
	set_changed(last != m_data.m_MQTT_password);
}

const char* ROBO_settings::MQTT_ID()
{
	return m_data.m_MQTT_ID;
}

void ROBO_settings::set_MQTT_ID(const std::string& MQTT_ID)
{
	const std::string last = m_data.m_MQTT_ID;
	zero_strncpy(MQTT_ID, m_data.m_MQTT_ID, s_data::SIZES::MQTT_ID);
	set_changed(last != m_data.m_MQTT_ID);
}

std::string ROBO_settings::MQTT_site()
{
	return m_data.m_MQTT_site;
}

void ROBO_settings::set_MQTT_site(const std::string& MQTT_site)
{
	const std::string last = m_data.m_MQTT_site;
	zero_strncpy(MQTT_site, m_data.m_MQTT_site, s_data::SIZES::MQTT_SITE);
	set_changed(last != m_data.m_MQTT_site);
}

std::string ROBO_settings::MQTT_unit()
{
	return m_data.m_MQTT_unit;
}

void ROBO_settings::set_MQTT_unit(const std::string& MQTT_unit)
{
	const std::string last = m_data.m_MQTT_unit;
	zero_strncpy(MQTT_unit, m_data.m_MQTT_unit, s_data::SIZES::MQTT_UNIT);
	set_changed(last != m_data.m_MQTT_unit);
}

std::string ROBO_settings::NTP_host()
{
	return m_data.m_NTP_host;
}

void ROBO_settings::set_NTP_host(const std::string& NTP_host)
{
	const std::string last = m_data.m_NTP_host;
	zero_strncpy(NTP_host, m_data.m_NTP_host, s_data::SIZES::NTP_HOST);
	correct_NTP_host();
	set_changed(last != m_data.m_NTP_host);
}

std::string ROBO_settings::NTP_secondary_host()
{
	return m_data.m_NTP_secondary_host;
}

void ROBO_settings::set_NTP_secondary_host(const std::string& NTP_secondary_host)
{
	const std::string last = m_data.m_NTP_secondary_host;
	zero_strncpy(NTP_secondary_host, m_data.m_NTP_secondary_host, s_data::SIZES::NTP_HOST);
	correct_NTP_secondary_host();
	set_changed(last != m_data.m_NTP_secondary_host);
}

uint16_t ROBO_settings::NTP_request_interval()
{
	return m_data.m_NTP_request_interval;
}

void ROBO_settings::set_NTP_request_interval(const uint16_t NTP_request_interval)
{
	const uint16_t last = m_data.m_NTP_request_interval;
	m_data.m_NTP_request_interval = NTP_request_interval;
	correct_NTP_request_interval();
	set_changed(last != m_data.m_NTP_request_interval);
}

uint8_t ROBO_settings::NTP_retry_interval()
{
	return m_data.m_NTP_retry_interval;
}

void ROBO_settings::set_NTP_retry_interval(const uint8_t NTP_retry_interval)
{
	const uint8_t last = m_data.m_NTP_retry_interval;
	m_data.m_NTP_retry_interval = NTP_retry_interval;
	correct_NTP_retry_interval();
	set_changed(last != m_data.m_NTP_retry_interval);
}

std::string ROBO_settings::TZ()
{
	return m_data.m_TZ;
}

void ROBO_settings::set_TZ(const std::string& TZ)
{
	const std::string last = m_data.m_TZ;
	zero_strncpy(TZ, m_data.m_TZ, s_data::SIZES::TZ);
	correct_TZ();
	set_changed(last != m_data.m_TZ);
}

bool ROBO_settings::tabulation()
{
	return m_data.m_tabulation;
}

void ROBO_settings::set_tabulation(const bool tabulation)
{
	const bool last = m_data.m_tabulation;
	m_data.m_tabulation = tabulation;
	set_changed(last != m_data.m_tabulation);
}

ROBO_settings::checksum_t ROBO_settings::calculate_checksum(const uint8_t* bank) const
{
	checksum_t checksum = 0;
	for (const auto& item : m_data_items)
	{
		for (off_t j = 0; j < item.m_size; ++j)
		{
			checksum += *bank++;
		}
		checksum += item.m_size;
	}
	return checksum;
}

void ROBO_settings::clear()
{
	for (const auto& item: m_data_items)
	{
		memset(item.m_data, 0, item.m_size);
	}
}

esp_err_t ROBO_settings::initialize()
{
	m_bank_size = 0;
	for (const auto& item: m_data_items)
	{
		m_bank_size += item.m_size;
	}
	m_bank_size += sizeof(checksum_t);
	m_bank.resize(m_bank_size);
	const esp_err_t err = read();
	if (err == ESP_OK)
	{
		correct_data();
	}
	return err;
}

void ROBO_settings::process_raw()
{
	if (!m_NVS_storage.idle())
	{
		m_NVS_storage.process();
		return;
	}
	if (idle() || ROBO_timer::millis() < m_write_retry_at)
	{
		return;
	}
	const bool first = m_task == e_tasks::BANK_1;
	const off_t offset = first ? NVRAM_OFFSET : NVRAM_OFFSET + m_bank_size;
	esp_err_t err = ESP_OK;
	if (!m_write_started)
	{
		err = m_NVS_storage.write(offset, m_bank_size, m_bank.data());
		m_write_started = err == ESP_OK;
		if (m_write_started && !m_NVS_storage.idle())
		{
			return;
		}
	}
	if (m_write_started)
	{
		err = m_NVS_storage.write_result();
		m_write_started = false;
	}
	if (err != ESP_OK)
	{
		ESP_LOGW(TAG, "Settings bank %u write failed: %s", first ? 0u : 1u, esp_err_to_name(err));
		if (!m_write_retry_at)
		{
			ROBO_log::write(first ? "Settings bank 0 write failed" : "Settings bank 1 write failed", ROBO_log::e_level::WARNING);
		}
		m_write_retry_at = ROBO_timer::millis() + RETRY_TIMEOUT;
		return;
	}
	if (m_write_retry_at)
	{
		ROBO_log::write(first ? "Settings bank 0 write recovered" : "Settings bank 1 write recovered");
	}
	m_write_retry_at = 0;
	m_task = first ? e_tasks::BANK_2 : e_tasks::IDLE;
}

esp_err_t ROBO_settings::read_bank(const int bank, uint8_t* data)
{
	if (const esp_err_t err = m_NVS_storage.read(NVRAM_OFFSET + bank * m_bank_size, m_bank_size, data); err != ESP_OK)
	{
		return err;
	}
	checksum_t stored_checksum;
	std::memcpy(&stored_checksum, data + m_bank_size - sizeof(stored_checksum), sizeof(stored_checksum));
	return stored_checksum == calculate_checksum(data) ? ESP_OK : ESP_ERR_INVALID_CRC;
}

esp_err_t ROBO_settings::read()
{
	if (m_RESET)
	{
		clear();
		return ESP_OK;
	}
	std::vector<uint8_t> data(m_bank_size);
	const esp_err_t first = read_bank(0, data.data());
	if (first != ESP_OK)
	{
		const esp_err_t second = read_bank(1, data.data());
		if (second != ESP_OK)
		{
			if (first == ESP_ERR_INVALID_CRC && second == ESP_ERR_INVALID_CRC)
			{
				ROBO_log::write("Settings checksum invalid in both banks", ROBO_log::e_level::WARNING);
				clear();
				return ESP_OK;
			}
			ROBO_log::write("Settings read failed", ROBO_log::e_level::ERROR);
			return first != ESP_ERR_INVALID_CRC ? first : second;
		}
		ROBO_log::write("Settings restored from backup bank", ROBO_log::e_level::WARNING);
	}
	const uint8_t* src = data.data();
	for (const auto& item : m_data_items)
	{
		std::memcpy(item.m_data, src, item.m_size);
		src += item.m_size;
	}
	return ESP_OK;
}

void ROBO_settings::set_RESET(const bool RESET)
{
	m_RESET = RESET;
}

void ROBO_settings::write()
{
	if (!idle())
	{
		return;
	}
	uint8_t* bank = m_bank.data();
	for (const auto& item: m_data_items)
	{
		memcpy(bank, item.m_data, item.m_size);
		bank += item.m_size;
	}
	const checksum_t checksum = calculate_checksum(m_bank.data());
	std::memcpy(bank, &checksum, sizeof(checksum));
	m_task = e_tasks::BANK_1;
}
