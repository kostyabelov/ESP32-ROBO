#include "IR.h"
#include <esp_check.h>

esp_err_t ROBO_IR::initialize()
{
	_QueueHandle = xQueueCreate(__queue_size, sizeof(__packet));
	ESP_RETURN_ON_FALSE(_QueueHandle != nullptr, ESP_FAIL, __TAG, "Failed to create Queue");
	return ESP_OK;
}

ROBO_IR::__type_packet_optional ROBO_IR::next_packet()
{
	__packet packet;
	return xQueueReceive(_QueueHandle, &packet, (TickType_t)0) == pdTRUE ? __type_packet_optional(packet) : std::nullopt;
}

void ROBO_IR::queue_packet(const __packet& packet)
{
	if (pdPASS != xQueueSend(_QueueHandle, &packet, 0))
	{
		ESP_LOGW(__TAG, "IR packet queue full");
	}
}

QueueHandle_t ROBO_IR::_QueueHandle = {};
