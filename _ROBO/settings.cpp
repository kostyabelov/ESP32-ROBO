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
	if (__toggle == state)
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
	if ('\0' == _data._device_name[0])
	{
		zero_strncpy(__data::defaults::device_name, _data._device_name, __data::sizes::device_name);
	}
}

void ROBO_settings::correct_WIFI_SSID()
{
	if ('\0' == _data._WIFI_SSID[0])
	{
		zero_strncpy(__data::defaults::WIFI_SSID, _data._WIFI_SSID, __data::sizes::WIFI_SSID);
	}
}

void ROBO_settings::correct_WIFI_password()
{
	if ('\0' == _data._WIFI_password[0])
	{
		zero_strncpy(__data::defaults::WIFI_password, _data._WIFI_password, __data::sizes::WIFI_password);
	}
}

void ROBO_settings::correct_update_host()
{
	if ('\0' == _data._update_host[0])
	{
		zero_strncpy(__data::defaults::update_host, _data._update_host, __data::sizes::update_host);
	}
}

void ROBO_settings::correct_update_port()
{
	if (0 == _data._update_port)
	{
		_data._update_port = __data::defaults::update_port;
	}
}

void ROBO_settings::correct_update_binary()
{
	if ('\0' == _data._update_binary[0])
	{
		zero_strncpy(__data::defaults::update_binary, _data._update_binary, __data::sizes::update_binary);
	}
}

void ROBO_settings::correct_MQTT_host()
{
	if ('\0' == _data._MQTT_host[0])
	{
		zero_strncpy(__data::defaults::MQTT_host, _data._MQTT_host, __data::sizes::MQTT_host);
	}
}

void ROBO_settings::correct_MQTT_port()
{
	if (0 == _data._MQTT_port)
	{
		_data._MQTT_port = __data::defaults::MQTT_port;
	}
}

void ROBO_settings::correct_NTP_host()
{
	if ('\0' == _data._NTP_host[0])
	{
		zero_strncpy(__data::defaults::NTP_host, _data._NTP_host, __data::sizes::NTP_host);
	}
}

void ROBO_settings::correct_NTP_secondary_host()
{
	if ('\0' == _data._NTP_secondary_host[0])
	{
		zero_strncpy(__data::defaults::NTP_secondary_host, _data._NTP_secondary_host, __data::sizes::NTP_host);
	}
}

void ROBO_settings::correct_NTP_request_interval()
{
	if (0 == _data._NTP_request_interval)
	{
		_data._NTP_request_interval = __NTP::default_request_interval;
		return;
	}
	if (_data._NTP_request_interval > __NTP::maximal_request_interval)
	{
		_data._NTP_request_interval = __NTP::maximal_request_interval;
	}
}

void ROBO_settings::correct_NTP_retry_interval()
{
	if (_data._NTP_retry_interval < __NTP::minimal_retry_interval)
	{
		_data._NTP_retry_interval = __NTP::minimal_retry_interval;
		return;
	}
	if (_data._NTP_retry_interval > __NTP::maximal_retry_interval)
	{
		_data._NTP_retry_interval = __NTP::maximal_retry_interval;
	}
}

void ROBO_settings::correct_TZ()
{
	if ('\0' == _data._TZ[0])
	{
		zero_strncpy(__data::defaults::TZ, _data._TZ, __data::sizes::TZ);
	}
}

const std::string ROBO_settings::device_name()
{
	return _data._device_name;
}

void ROBO_settings::set_device_name(const std::string& device_name)
{
	const std::string last = _data._device_name;
	zero_strncpy(device_name.c_str(), _data._device_name, __data::sizes::device_name);
	correct_device_name();
	set_changed(last != _data._device_name);
}

const std::string ROBO_settings::device_password()
{
	return _data._device_password;
}

void ROBO_settings::set_device_password(const std::string& device_password)
{
	const std::string last = _data._device_password;
	zero_strncpy(device_password.c_str(), _data._device_password, __data::sizes::device_password);
	set_changed(last != _data._device_password);
}

const std::string ROBO_settings::WIFI_SSID()
{
	return _data._WIFI_SSID;
}

void ROBO_settings::set_WIFI_SSID(const std::string& WIFI_SSID)
{
	const std::string last = _data._WIFI_SSID;
	zero_strncpy(WIFI_SSID.c_str(), _data._WIFI_SSID, __data::sizes::WIFI_SSID);
	set_changed(last != _data._WIFI_SSID);
}

const std::string ROBO_settings::WIFI_password()
{
	return _data._WIFI_password;
}

void ROBO_settings::set_WIFI_password(const std::string& WIFI_password)
{
	const std::string last = _data._WIFI_password;
	zero_strncpy(WIFI_password.c_str(), _data._WIFI_password, __data::sizes::WIFI_password);
	set_changed(last != _data._WIFI_password);
}

const std::string ROBO_settings::update_host()
{
	return _data._update_host;
}

void ROBO_settings::set_update_host(const std::string& update_host)
{
	const std::string last = _data._update_host;
	zero_strncpy(update_host.c_str(), _data._update_host, __data::sizes::update_host);
	set_changed(last != _data._update_host);
}

uint16_t ROBO_settings::update_port()
{
	return _data._update_port;
}

void ROBO_settings::set_update_port(const uint16_t update_port)
{
	const uint16_t last = _data._update_port;
	_data._update_port = update_port;
	correct_update_port();
	set_changed(last != _data._update_port);
}

const std::string ROBO_settings::update_binary()
{
	return _data._update_binary;
}

void ROBO_settings::set_update_binary(const std::string& update_binary)
{
	const std::string last = _data._update_binary;
	zero_strncpy(update_binary.c_str(), _data._update_binary, __data::sizes::update_binary);
	set_changed(last != _data._update_binary);
}

const char* ROBO_settings::MQTT_host()
{
	return _data._MQTT_host;
}

void ROBO_settings::set_MQTT_host(const std::string& MQTT_host)
{
	const std::string last = _data._MQTT_host;
	zero_strncpy(MQTT_host, _data._MQTT_host, __data::sizes::MQTT_host);
	correct_MQTT_host();
	set_changed(last != _data._MQTT_host);
}

uint16_t ROBO_settings::MQTT_port()
{
	return _data._MQTT_port;
}

void ROBO_settings::set_MQTT_port(const uint16_t MQTT_port)
{
	const uint16_t last = _data._MQTT_port;
	_data._MQTT_port = MQTT_port;
	correct_MQTT_port();
	set_changed(last != _data._MQTT_port);
}

const char* ROBO_settings::MQTT_login()
{
	return _data._MQTT_login;
}

void ROBO_settings::set_MQTT_login(const std::string& MQTT_login)
{
	const std::string last = _data._MQTT_login;
	zero_strncpy(MQTT_login, _data._MQTT_login, __data::sizes::MQTT_login);
	set_changed(last != _data._MQTT_login);
}

const char* ROBO_settings::MQTT_password()
{
	return _data._MQTT_password;
}

void ROBO_settings::set_MQTT_password(const std::string& MQTT_password)
{
	const std::string last = _data._MQTT_password;
	zero_strncpy(MQTT_password, _data._MQTT_password, __data::sizes::MQTT_password);
	set_changed(last != _data._MQTT_password);
}

const char* ROBO_settings::MQTT_ID()
{
	return _data._MQTT_ID;
}

void ROBO_settings::set_MQTT_ID(const std::string& MQTT_ID)
{
	const std::string last = _data._MQTT_ID;
	zero_strncpy(MQTT_ID, _data._MQTT_ID, __data::sizes::MQTT_ID);
	set_changed(last != _data._MQTT_ID);
}

const std::string ROBO_settings::MQTT_site()
{
	return _data._MQTT_site;
}

void ROBO_settings::set_MQTT_site(const std::string& MQTT_site)
{
	const std::string last = _data._MQTT_site;
	zero_strncpy(MQTT_site, _data._MQTT_site, __data::sizes::MQTT_site);
	set_changed(last != _data._MQTT_site);
}

const std::string ROBO_settings::MQTT_unit()
{
	return _data._MQTT_unit;
}

void ROBO_settings::set_MQTT_unit(const std::string& MQTT_unit)
{
	const std::string last = _data._MQTT_unit;
	zero_strncpy(MQTT_unit, _data._MQTT_unit, __data::sizes::MQTT_unit);
	set_changed(last != _data._MQTT_unit);
}

const std::string ROBO_settings::NTP_host()
{
	return _data._NTP_host;
}

void ROBO_settings::set_NTP_host(const std::string& NTP_host)
{
	const std::string last = _data._NTP_host;
	zero_strncpy(NTP_host, _data._NTP_host, __data::sizes::NTP_host);
	correct_NTP_host();
	set_changed(last != _data._NTP_host);
}

const std::string ROBO_settings::NTP_secondary_host()
{
	return _data._NTP_secondary_host;
}

void ROBO_settings::set_NTP_secondary_host(const std::string& NTP_secondary_host)
{
	const std::string last = _data._NTP_secondary_host;
	zero_strncpy(NTP_secondary_host, _data._NTP_secondary_host, __data::sizes::NTP_host);
	correct_NTP_secondary_host();
	set_changed(last != _data._NTP_secondary_host);
}

uint16_t ROBO_settings::NTP_request_interval()
{
	return _data._NTP_request_interval;
}

void ROBO_settings::set_NTP_request_interval(const uint16_t NTP_request_interval)
{
	const uint16_t last = _data._NTP_request_interval;
	_data._NTP_request_interval = NTP_request_interval;
	correct_NTP_request_interval();
	set_changed(last != _data._NTP_request_interval);
}

uint8_t ROBO_settings::NTP_retry_interval()
{
	return _data._NTP_retry_interval;
}

void ROBO_settings::set_NTP_retry_interval(const uint8_t NTP_retry_interval)
{
	const uint8_t last = _data._NTP_retry_interval;
	_data._NTP_retry_interval = NTP_retry_interval;
	correct_NTP_retry_interval();
	set_changed(last != _data._NTP_retry_interval);
}

const std::string ROBO_settings::TZ()
{
	return _data._TZ;
}

void ROBO_settings::set_TZ(const std::string& TZ)
{
	const std::string last = _data._TZ;
	zero_strncpy(TZ, _data._TZ, __data::sizes::TZ);
	correct_TZ();
	set_changed(last != _data._TZ);
}

bool ROBO_settings::tabulation()
{
	return _data._tabulation;
}

void ROBO_settings::set_tabulation(const bool tabulation)
{
	const bool last = _data._tabulation;
	_data._tabulation = tabulation;
	set_changed(last != _data._tabulation);
}

ROBO_settings::__type_checksum ROBO_settings::calculate_checksum(const uint8_t* bank) const
{
	__type_checksum checksum = 0;
	for (const auto& item : _data_items)
	{
		for (off_t j = 0; j < item._size; ++j)
		{
			checksum += *bank++;
		}
		checksum += item._size;
	}
	return checksum;
}

void ROBO_settings::clear()
{
	for (int i = 0; i < _data_items.size(); ++i)
	{
		memset(_data_items.at(i)._data, 0, _data_items.at(i)._size);
	}
}

esp_err_t ROBO_settings::initialize()
{
	_bank_size = 0;
	for (int i = 0; i < _data_items.size(); ++i)
	{
		_bank_size += _data_items.at(i)._size;
	}
	_bank_size += sizeof(__type_checksum);
	const esp_err_t err = read();
	if (err == ESP_OK)
	{
		correct_data();
	}
	return err;
}

void ROBO_settings::process_raw()
{
	if (!_NVS_storage.idle())
	{
		_NVS_storage.process();
		return;
	}
	if (idle() || ROBO_timer::millis() < _write_retry_at)
	{
		return;
	}
	const bool first = _task == __tasks::bank_1;
	const off_t offset = first ? __NVRAM_offset : __NVRAM_offset + _bank_size;
	esp_err_t err = ESP_OK;
	if (!_write_started)
	{
		err = _NVS_storage.write(offset, _bank_size, _bank);
		_write_started = err == ESP_OK;
		if (_write_started && !_NVS_storage.idle())
		{
			return;
		}
	}
	if (_write_started)
	{
		err = _NVS_storage.write_result();
		_write_started = false;
	}
	if (err != ESP_OK)
	{
		ESP_LOGW(__TAG, "Settings bank %u write failed: %s", first ? 0u : 1u, esp_err_to_name(err));
		_write_retry_at = ROBO_timer::millis() + __retry_timeout;
		return;
	}
	_write_retry_at = 0;
	_task = first ? __tasks::bank_2 : __tasks::idle;
}

esp_err_t ROBO_settings::read_bank(const int bank, uint8_t* data)
{
	if (const esp_err_t err = _NVS_storage.read(__NVRAM_offset + bank * _bank_size, _bank_size, data); err != ESP_OK)
	{
		return err;
	}
	__type_checksum stored_checksum;
	std::memcpy(&stored_checksum, data + _bank_size - sizeof(stored_checksum), sizeof(stored_checksum));
	return stored_checksum == calculate_checksum(data) ? ESP_OK : ESP_ERR_INVALID_CRC;
}

esp_err_t ROBO_settings::read()
{
	if (_RESET)
	{
		clear();
		return ESP_OK;
	}
	std::vector<uint8_t> data(_bank_size);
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
	for (const auto& item : _data_items)
	{
		std::memcpy(item._data, src, item._size);
		src += item._size;
	}
	return ESP_OK;
}

void ROBO_settings::set_RESET(const bool RESET)
{
	_RESET = RESET;
}

void ROBO_settings::write()
{
	if (!idle())
	{
		return;
	}
	if (nullptr == _bank)
	{
		_bank = new uint8_t[_bank_size];
	}
	uint8_t* bank = _bank;
	for (int i = 0; i < _data_items.size(); ++i)
	{
		memcpy(bank, _data_items.at(i)._data, _data_items.at(i)._size);
		bank += _data_items.at(i)._size;
	}
	const __type_checksum checksum = calculate_checksum(_bank);
	std::memcpy(bank, &checksum, sizeof(checksum));
	_task = __tasks::bank_1;
}
