
#ifndef DHT11_H
#define DHT11_H

#include "driver/gpio.h"

#define DHT11_PIN GPIO_NUM_4

struct dht11_reading {
    double temperature;
    double humidity;
    bool success;
};

struct dht11_reading read_dht11(void);

#endif // DHT11_H
