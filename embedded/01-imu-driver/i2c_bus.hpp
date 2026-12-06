#pragma once

#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"


/* Pico GPIO PIN CONFIGURATION*/
#define I2C_PORT i2c0
#define I2C_SDA 4
#define I2C_SCL 5
#define MAX_BAUD 400*1000


/*Error handling for i2c_bus*/
enum class I2C_Bus_Status : uint8_t{
    Ok,
    Timeout,
    Nack,
    InvalidArgument,
    InvalidTransfer
};


