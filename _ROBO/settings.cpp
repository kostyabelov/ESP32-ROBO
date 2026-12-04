#include "settings.h"
#include "flags.h"
#include <cstring>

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
	if ('\0' == data_.device_name_[0])
	{
		zero_strncpy(__data::DEFAULTS::DEVICE_NAME, data_.device_name_, __data::SIZES::DEVICE_NAME);
	}
}

void ROBO_settings::correct_WIFI_SSID()
{
	if ('\0' == data_.WIFI_SSID_[0])
	{
		zero_strncpy(__data::DEFAULTS::WIFI_SSID, data_.WIFI_SSID_, __data::SIZES::WIFI_SSID);
	}
}

void ROBO_settings::correct_WIFI_password()
{
	if ('\0' == data_.WIFI_password_[0])
	{
		zero_strncpy(__data::DEFAULTS::WIFI_PASSWORD, data_.WIFI_password_, __data::SIZES::WIFI_PASSWORD);
	}
}

void ROBO_settings::correct_update_host()
{
	if ('\0' == data_.update_host_[0])
	{
		zero_strncpy(__data::DEFAULTS::UPDATE_HOST, data_.update_host_, __data::SIZES::UPDATE_HOST);
	}
}

void ROBO_settings::correct_update_port()
{
	if (0 == data_.update_port_)
	{
		data_.update_port_ = __data::DEFAULTS::UPDATE_PORT;
	}
}

void ROBO_settings::correct_update_binary()
{
	if ('\0' == data_.update_binary_[0])
	{
		zero_strncpy(__data::DEFAULTS::UPDATE_BINARY, data_.update_binary_, __data::SIZES::UPDATE_BINARY);
	}
}

void ROBO_settings::correct_MQTT_host()
{
	if ('\0' == data_.MQTT_host_[0])
	{
		zero_strncpy(__data::DEFAULTS::MQTT_HOST, data_.MQTT_host_, __data::SIZES::MQTT_HOST);
	}
}

void ROBO_settings::correct_MQTT_port()
{
	if (0 == data_.MQTT_port_)
	{
		data_.MQTT_port_ = __data::DEFAULTS::MQTT_PORT;
	}
}

void ROBO_settings::correct_NTP_host()
{
	if ('\0' == data_.NTP_host_[0])
	{
		zero_strncpy(__data::DEFAULTS::NTP_HOST, data_.NTP_host_, __data::SIZES::NTP_HOST);
	}
}

void ROBO_settings::correct_NTP_secondary_host()
{
	if ('\0' == data_.NTP_secondary_host_[0])
	{
		zero_strncpy(__data::DEFAULTS::NTP_SECONDARY_HOST, data_.NTP_secondary_host_, __data::SIZES::NTP_HOST);
	}
}

void ROBO_settings::correct_NTP_request_interval()
{
	if (0 == data_.NTP_request_interval_)
	{
		data_.NTP_request_interval_ = NTP::DEFAULT_REQUEST_INTERVAL;
		return;
	}
	if (data_.NTP_request_interval_ > NTP::MAXIMAL_REQUEST_INTERVAL)
	{
		data_.NTP_request_interval_ = NTP::MAXIMAL_REQUEST_INTERVAL;
	}
}

void ROBO_settings::correct_NTP_retry_interval()
{
	if (data_.NTP_retry_interval_ < NTP::MINIMAL_RETRY_INTERVAL)
	{
		data_.NTP_retry_interval_ = NTP::MINIMAL_RETRY_INTERVAL;
		return;
	}
	if (data_.NTP_retry_interval_ > NTP::MAXIMAL_RETRY_INTERVAL)
	{
		data_.NTP_retry_interval_ = NTP::MAXIMAL_RETRY_INTERVAL;
	}
}

void ROBO_settings::correct_TZ()
{
	if ('\0' == data_.TZ_[0])
	{
		zero_strncpy(__data::DEFAULTS::TZ, data_.TZ_, __data::SIZES::TZ);
	}
}

std::string ROBO_settings::device_name()
{
	return data_.device_name_;
}

void ROBO_settings::set_device_name(const std::string& device_name)
{
	const std::string last = data_.device_name_;
	zero_strncpy(device_name, data_.device_name_, __data::SIZES::DEVICE_NAME);
	correct_device_name();
	set_changed(last != data_.device_name_);
}

std::string ROBO_settings::device_password()
{
	return data_.device_password_;
}

void ROBO_settings::set_device_password(const std::string& device_password)
{
	const std::string last = data_.device_password_;
	zero_strncpy(device_password, data_.device_password_, __data::SIZES::DEVICE_PASSWORD);
	set_changed(last != data_.device_password_);
}

std::string ROBO_settings::WIFI_SSID()
{
	return data_.WIFI_SSID_;
}

void ROBO_settings::set_WIFI_SSID(const std::string& WIFI_SSID)
{
	const std::string last = data_.WIFI_SSID_;
	zero_strncpy(WIFI_SSID, data_.WIFI_SSID_, __data::SIZES::WIFI_SSID);
	correct_WIFI_SSID();
	set_changed(last != data_.WIFI_SSID_);
}

std::string ROBO_settings::WIFI_password()
{
	return data_.WIFI_password_;
}

void ROBO_settings::set_WIFI_password(const std::string& WIFI_password)
{
	const std::string last = data_.WIFI_password_;
	zero_strncpy(WIFI_password, data_.WIFI_password_, __data::SIZES::WIFI_PASSWORD);
	correct_WIFI_password();
	set_changed(last != data_.WIFI_password_);
}

std::string ROBO_settings::update_host()
{
	return data_.update_host_;
}

void ROBO_settings::set_update_host(const std::string& update_host)
{
	const std::string last = data_.update_host_;
	zero_strncpy(update_host, data_.update_host_, __data::SIZES::UPDATE_HOST);
	set_changed(last != data_.update_host_);
}

uint16_t ROBO_settings::update_port()
{
	return data_.update_port_;
}

void ROBO_settings::set_update_port(const uint16_t update_port)
{
	const uint16_t last = data_.update_port_;
	data_.update_port_ = update_port;
	correct_update_port();
	set_changed(last != data_.update_port_);
}

std::string ROBO_settings::update_binary()
{
	return data_.update_binary_;
}

void ROBO_settings::set_update_binary(const std::string& update_binary)
{
	const std::string last = data_.update_binary_;
	zero_strncpy(update_binary, data_.update_binary_, __data::SIZES::UPDATE_BINARY);
	set_changed(last != data_.update_binary_);
}

const char* ROBO_settings::MQTT_host()
{
	return data_.MQTT_host_;
}

void ROBO_settings::set_MQTT_host(const std::string& MQTT_host)
{
	const std::string last = data_.MQTT_host_;
	zero_strncpy(MQTT_host, data_.MQTT_host_, __data::SIZES::MQTT_HOST);
	correct_MQTT_host();
	set_changed(last != data_.MQTT_host_);
}

uint16_t ROBO_settings::MQTT_port()
{
	return data_.MQTT_port_;
}

void ROBO_settings::set_MQTT_port(const uint16_t MQTT_port)
{
	const uint16_t last = data_.MQTT_port_;
	data_.MQTT_port_ = MQTT_port;
	correct_MQTT_port();
	set_changed(last != data_.MQTT_port_);
}

const char* ROBO_settings::MQTT_login()
{
	return data_.MQTT_login_;
}

void ROBO_settings::set_MQTT_login(const std::string& MQTT_login)
{
	const std::string last = data_.MQTT_login_;
	zero_strncpy(MQTT_login, data_.MQTT_login_, __data::SIZES::MQTT_LOGIN);
	set_changed(last != data_.MQTT_login_);
}

const char* ROBO_settings::MQTT_password()
{
	return data_.MQTT_password_;
}

void ROBO_settings::set_MQTT_password(const std::string& MQTT_password)
{
	const std::string last = data_.MQTT_password_;
	zero_strncpy(MQTT_password, data_.MQTT_password_, __data::SIZES::MQTT_PASSWORD);
	set_changed(last != data_.MQTT_password_);
}

const char* ROBO_settings::MQTT_ID()
{
	return data_.MQTT_ID_;
}

void ROBO_settings::set_MQTT_ID(const std::string& MQTT_ID)
{
	const std::string last = data_.MQTT_ID_;
	zero_strncpy(MQTT_ID, data_.MQTT_ID_, __data::SIZES::MQTT_ID);
	set_changed(last != data_.MQTT_ID_);
}

std::string ROBO_settings::MQTT_site()
{
	return data_.MQTT_site_;
}

void ROBO_settings::set_MQTT_site(const std::string& MQTT_site)
{
	const std::string last = data_.MQTT_site_;
	zero_strncpy(MQTT_site, data_.MQTT_site_, __data::SIZES::MQTT_SITE);
	set_changed(last != data_.MQTT_site_);
}

std::string ROBO_settings::MQTT_unit()
{
	return data_.MQTT_unit_;
}

void ROBO_settings::set_MQTT_unit(const std::string& MQTT_unit)
{
	const std::string last = data_.MQTT_unit_;
	zero_strncpy(MQTT_unit, data_.MQTT_unit_, __data::SIZES::MQTT_UNIT);
	set_changed(last != data_.MQTT_unit_);
}

std::string ROBO_settings::NTP_host()
{
	return data_.NTP_host_;
}

void ROBO_settings::set_NTP_host(const std::string& NTP_host)
{
	const std::string last = data_.NTP_host_;
	zero_strncpy(NTP_host, data_.NTP_host_, __data::SIZES::NTP_HOST);
	correct_NTP_host();
	set_changed(last != data_.NTP_host_);
}

std::string ROBO_settings::NTP_secondary_host()
{
	return data_.NTP_secondary_host_;
}

void ROBO_settings::set_NTP_secondary_host(const std::string& NTP_secondary_host)
{
	const std::string last = data_.NTP_secondary_host_;
	zero_strncpy(NTP_secondary_host, data_.NTP_secondary_host_, __data::SIZES::NTP_HOST);
	correct_NTP_secondary_host();
	set_changed(last != data_.NTP_secondary_host_);
}

uint16_t ROBO_settings::NTP_request_interval()
{
	return data_.NTP_request_interval_;
}

void ROBO_settings::set_NTP_request_interval(const uint16_t NTP_request_interval)
{
	const uint16_t last = data_.NTP_request_interval_;
	data_.NTP_request_interval_ = NTP_request_interval;
	correct_NTP_request_interval();
	set_changed(last != data_.NTP_request_interval_);
}

uint8_t ROBO_settings::NTP_retry_interval()
{
	return data_.NTP_retry_interval_;
}

void ROBO_settings::set_NTP_retry_interval(const uint8_t NTP_retry_interval)
{
	const uint8_t last = data_.NTP_retry_interval_;
	data_.NTP_retry_interval_ = NTP_retry_interval;
	correct_NTP_retry_interval();
	set_changed(last != data_.NTP_retry_interval_);
}

std::string ROBO_settings::TZ()
{
	return data_.TZ_;
}

void ROBO_settings::set_TZ(const std::string& TZ)
{
	const std::string last = data_.TZ_;
	zero_strncpy(TZ, data_.TZ_, __data::SIZES::TZ);
	correct_TZ();
	set_changed(last != data_.TZ_);
}

bool ROBO_settings::tabulation()
{
	return data_.tabulation_;
}

void ROBO_settings::set_tabulation(const bool tabulation)
{
	const bool last = data_.tabulation_;
	data_.tabulation_ = tabulation;
	set_changed(last != data_.tabulation_);
}

ROBO_settings::checksum_t ROBO_settings::calculate_checksum(const uint8_t* bank) const
{
	checksum_t checksum = 0;
	for (const auto& item : data_items_)
	{
		for (off_t j = 0; j < item.size_; ++j)
		{
			checksum += *bank++;
		}
		checksum += item.size_;
	}
	return checksum;
}

void ROBO_settings::clear()
{
	for (const auto& item: data_items_)
	{
		memset(item.data_, 0, item.size_);
	}
}

esp_err_t ROBO_settings::initialize()
{
	bank_size_ = 0;
	for (const auto& item: data_items_)
	{
		bank_size_ += item.size_;
	}
	bank_size_ += sizeof(checksum_t);
	bank_.resize(bank_size_);
	const esp_err_t err = read();
	if (err == ESP_OK)
	{
		correct_data();
	}
	return err;
}

void ROBO_settings::process_raw()
{
	if (!NVS_storage_.idle())
	{
		NVS_storage_.process();
		return;
	}
	if (idle() || ROBO_timer::millis() < write_retry_at_)
	{
		return;
	}
	const bool first = task_ == __tasks::BANK_1;
	const off_t offset = first ? NVRAM_OFFSET : NVRAM_OFFSET + bank_size_;
	esp_err_t err = ESP_OK;
	if (!write_started_)
	{
		err = NVS_storage_.write(offset, bank_size_, bank_.data());
		write_started_ = err == ESP_OK;
		if (write_started_ && !NVS_storage_.idle())
		{
			return;
		}
	}
	if (write_started_)
	{
		err = NVS_storage_.write_result();
		write_started_ = false;
	}
	if (err != ESP_OK)
	{
		ESP_LOGW(TAG, "Settings bank %u write failed: %s", first ? 0u : 1u, esp_err_to_name(err));
		write_retry_at_ = ROBO_timer::millis() + RETRY_TIMEOUT;
		return;
	}
	write_retry_at_ = 0;
	task_ = first ? __tasks::BANK_2 : __tasks::IDLE;
}

esp_err_t ROBO_settings::read_bank(const int bank, uint8_t* data)
{
	if (const esp_err_t err = NVS_storage_.read(NVRAM_OFFSET + bank * bank_size_, bank_size_, data); err != ESP_OK)
	{
		return err;
	}
	checksum_t stored_checksum;
	std::memcpy(&stored_checksum, data + bank_size_ - sizeof(stored_checksum), sizeof(stored_checksum));
	return stored_checksum == calculate_checksum(data) ? ESP_OK : ESP_ERR_INVALID_CRC;
}

esp_err_t ROBO_settings::read()
{
	if (RESET_)
	{
		clear();
		return ESP_OK;
	}
	std::vector<uint8_t> data(bank_size_);
	const esp_err_t first = read_bank(0, data.data());
	if (first != ESP_OK)
	{
		const esp_err_t second = read_bank(1, data.data());
		if (second != ESP_OK)
		{
			if (first == ESP_ERR_INVALID_CRC && second == ESP_ERR_INVALID_CRC)
			{
				clear();
				return ESP_OK;
			}
			return first != ESP_ERR_INVALID_CRC ? first : second;
		}
	}
	const uint8_t* src = data.data();
	for (const auto& item : data_items_)
	{
		std::memcpy(item.data_, src, item.size_);
		src += item.size_;
	}
	return ESP_OK;
}

void ROBO_settings::set_RESET(const bool RESET)
{
	RESET_ = RESET;
}

void ROBO_settings::write()
{
	if (!idle())
	{
		return;
	}
	uint8_t* bank = bank_.data();
	for (const auto& item: data_items_)
	{
		memcpy(bank, item.data_, item.size_);
		bank += item.size_;
	}
	const checksum_t checksum = calculate_checksum(bank_.data());
	std::memcpy(bank, &checksum, sizeof(checksum));
	task_ = __tasks::BANK_1;
}
