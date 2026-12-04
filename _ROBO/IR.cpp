#include "IR.h"
#include <esp_check.h>

esp_err_t ROBO_IR::initialize()
{
	m_QueueHandle = xQueueCreate(QUEUE_SIZE, sizeof(__packet));
	ESP_RETURN_ON_FALSE(m_QueueHandle != nullptr, ESP_FAIL, TAG, "Failed to create Queue");
	return ESP_OK;
}

ROBO_IR::packet_optional_t ROBO_IR::next_packet()
{
	__packet packet;
	return xQueueReceive(m_QueueHandle, &packet, 0) == pdTRUE ? packet_optional_t(packet) : std::nullopt;
}

void ROBO_IR::queue_packet(const __packet& packet)
{
	if (pdPASS != xQueueSend(m_QueueHandle, &packet, 0))
	{
		ESP_LOGW(TAG, "IR packet queue full");
	}
}

QueueHandle_t ROBO_IR::m_QueueHandle{};
