
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "dht11.h"

static const char *TAG = "THERMAL_CORE";

extern "C" void app_main(void)
{
    ESP_LOGI(TAG, "Active Thermal Control System Initialized.");
    
    while (1) {
        struct dht11_reading reading = read_dht11();
        
        if (reading.success) {
            ESP_LOGI(TAG, "Telemetry Packet -> Temp: %.1f°C | Humidity: %.1f%%", reading.temperature, reading.humidity);
        } else {
            ESP_LOGI(TAG, "Telemetry Fault: Failed to read from DHT11: Thermal and Humidity Sensor.");
        }
        
        vTaskDelay(2000 / portTICK_PERIOD_MS); // readings spaced apart 2 seconds
    }
}
