# FreeRTOS в ESP32-ROBO

[README](../README.md) · [Архитектура](architecture.md) · [MQTT](mqtt.md)

## Модель выполнения

В ROOM и WST прикладные компоненты последовательно обслуживаются в основном цикле app_main(). Классы семейства ROBO_thread предоставляют общий интерфейс process(), но не создают отдельную задачу FreeRTOS для каждого компонента.

Системные задачи ESP-IDF и сетевые callbacks выполняются в собственных контекстах. Передача событий в прикладную логику осуществляется через соответствующие механизмы синхронизации.

В CONTROL измерение напряжений и обслуживание звуковой индикации вынесены в дополнительную задачу auxilary.

```mermaid
flowchart TD
    subgraph AUX["CONTROL: auxilary"]
        A[ADC continuous] --> M[Обработка измерений]
        B[Звуковая индикация]
    end
    M --> Q["Snapshot queue: 1"]
    subgraph MAIN["app_main"]
        P[Приём измерений] --> C[Анализ электропитания]
        C --> U[MQTT / CLI / дисплей]
    end
    Q --> P
    E[ESP-MQTT callback] --> F[Очереди MQTT]
    F --> U
```

## Создание дополнительной задачи

В основной конфигурации CONTROL (ESP32-S3) задача закреплена за ядром 1 через xTaskCreateStaticPinnedToCore(). Для ESP32-S2 используется xTaskCreateStatic(). Приоритет наследуется по значению от текущей задачи через uxTaskPriorityGet(NULL).

TCB размещён статически, память стека выделяется при инициализации с предпочтением PSRAM и fallback во внутреннюю RAM. Результаты выделения памяти и создания задачи проверяются.

Цикл задачи:

```cpp
static void auxilary(void* args)
{
	while (true)
	{
		CONTROL_voltage_measure::process();
		SYSTEM_beeper.process();
	}
}
```

Закрепление задачи за ядром не заменяет синхронизацию общих данных и само по себе не гарантирует жёстких временных ограничений.

## ADC continuous

Измерения выполняются в дополнительной задаче. ROBO_ADC::read() вызывает adc_continuous_read() с нулевым timeout. Если данных пока нет, задача вызывает vTaskDelay(1) и повторяет чтение.

В текущей конфигурации CONTROL callback ADC не используется: при настройке передаётся NULL. Обработка выборок выполняется в контексте задачи, а не ISR.

При ошибке чтения или истечении интервала 500 мс ADC останавливается, внутренний буфер очищается, результаты инвалидируются и публикуются для потребителя.

## Передача результатов между задачами

Производитель формирует snapshot всех каналов измерения вместе с timestamp:

```cpp
s_measure_snapshot snapshot{};
std::memcpy(snapshot.m_results, measure_results, sizeof(measure_results));
snapshot.m_timestamp_micros = ROBO_timer::micros();
xQueueOverwrite(queue_handle, &snapshot);
```

Очередь имеет длину 1. Для управления электропитанием требуется последнее измерение, а не накопленная история. Если потребитель ещё не прочитал предыдущий snapshot, он заменяется новым.

FreeRTOS копирует структуру целиком. Производитель работает со своим массивом результатов, потребитель — со своей копией. Для передачи этого snapshot отдельный mutex не требуется.

Потребитель использует xQueueReceive() с нулевым timeout. Принимаются результаты возрастом не более заданного интервала актуальности (1 секунда). При отсутствии свежих измерений после deadline результаты инвалидируются.

```mermaid
sequenceDiagram
    participant A as auxilary
    participant Q as Queue (1)
    participant M as app_main
    A->>Q: Snapshot A
    A->>Q: Snapshot B (overwrite)
    M->>Q: xQueueReceive
    Q-->>M: Snapshot B
    Note over M: Проверка timestamp
    Note over M: Анализ или инвалидация
```

## Выбор механизмов синхронизации

| Механизм | Применение | Семантика |
|---|---|---|
| Queue, длина 1 | Snapshot ADC | Последнее измерение |
| Queue, длина 1 | Состояние MQTT | Последнее состояние подключения |
| Queue, длина 8 | Входящие MQTT-сообщения | FIFO с ограниченной ёмкостью |
| vTaskDelay(1) | Ожидание данных ADC | Передача управления планировщику |
| std::mutex / std::lock_guard | Системный журнал | Взаимное исключение, RAII |

Очереди используются для передачи данных между контекстами, mutex — для защиты совместно используемого ресурса. Последовательное выполнение прикладных компонентов позволяет не вводить отдельные блокировки между ними без необходимости.

Подробнее об асинхронном сетевом обмене: [MQTT](mqtt.md).

## Исходники

- [CONTROL/main/CONTROL.cpp](../CONTROL/main/CONTROL.cpp#L380-L494) — создание задачи и основной цикл.
- [power_control.cpp](../_ROBO/_HOME/_CONTROL/power_control.cpp) — ADC, snapshot и контроль актуальности.
- [power_control.h](../_ROBO/_HOME/_CONTROL/power_control.h) — параметры измерений и очереди.
- [ADC.cpp](../_ROBO/ADC.cpp) — обёртка ADC continuous.
- [ROOM.cpp](../ROOM/main/ROOM.cpp) и [WST.cpp](../WST/main/WST.cpp) — основные циклы.
- [base_thread.cpp](../_ROBO/base_thread.cpp) — обслуживание компонентов.
- [MQTT processor](../_ROBO/_MQTT/processor.cpp) — передача сетевых событий.
- [log.cpp](../_ROBO/log.cpp) — синхронизация журнала.
