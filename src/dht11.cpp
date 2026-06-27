
#include "dht11.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_rom_sys.h"

// Func to wait for pin state with timeout
static int wait_for_state(int state, int timeout_us) {
    int us = 0;
    while (gpio_get_level(DHT11_PIN) != state) {
        if (us >= timeout_us) return -1;
        esp_rom_delay_us(1);
        us++;
    }
    return us;
}

struct dht11_reading read_dht11(void) {
    struct dht11_reading result = {0.0, 0.0, false};
    uint8_t data[5] = {0, 0, 0, 0, 0};
    
    // Host start signal
    gpio_set_direction(DHT11_PIN, GPIO_MODE_OUTPUT);
    gpio_set_level(DHT11_PIN, 0);
    vTaskDelay(20 / portTICK_PERIOD_MS); // pulling low for 20 ms
    
    gpio_set_level(DHT11_PIN, 1);
    esp_rom_delay_us(30); // pulling high for 30 us
    
    gpio_set_direction(DHT11_PIN, GPIO_MODE_INPUT); // switching to input and checking sensor response
    
    if (wait_for_state(0, 100) < 0) return result; // wait for sensor pulling low
    if (wait_for_state(1, 100) < 0) return result; // wait for sensor pulling high
    if (wait_for_state(0, 100) < 0) return result; // wait for first data bit
    
    // taking in 40 bits of data
    for (int i = 0; i < 40; i++) {
        if (wait_for_state(1, 60) < 0) return result; //wait for low period to end
        
        // measure high pull pulse length
        int high_dur = wait_for_state(0, 100);
        if (high_dur < 0) return result;
        
        // bit index
        int byte_idx = i / 8;
        data[byte_idx] <<= 1;
        if (high_dur > 40) { // if high longer than 40us, it's a 1
            data[byte_idx] |= 1;
        }
    }
    
    // Checksum verification
    if (data[4] == ((data[0] + data[1] + data[2] + data[3]) & 0xFF)) {
        result.humidity = (double)data[0] + ((double)data[1] / 10.0);
        result.temperature = (double)data[2] + ((double)data[3] / 10.0);
        result.success = true;
    }
    
    return result;
}
