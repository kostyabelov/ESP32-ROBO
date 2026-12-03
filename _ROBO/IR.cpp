#include "IR.h"
#include <esp_check.h>

esp_err_t ROBO_IR::initialize()
{
	_QueueHandle = xQueueCreate(QUEUE_SIZE, sizeof(packet_t));
	ESP_RETURN_ON_FALSE(_QueueHandle != nullptr, ESP_FAIL, TAG, "Failed to create Queue");
	return ESP_OK;
}

ROBO_IR::packet_optional_t ROBO_IR::next_packet()
{
	packet_t packet;
	return xQueueReceive(_QueueHandle, &packet, 0) == pdTRUE ? packet_optional_t(packet) : std::nullopt;
}

void ROBO_IR::queue_packet(const packet_t& packet)
{
	if (pdPASS != xQueueSend(_QueueHandle, &packet, 0))
	{
		ESP_LOGW(TAG, "IR packet queue full");
	}
}

QueueHandle_t ROBO_IR::_QueueHandle{};
