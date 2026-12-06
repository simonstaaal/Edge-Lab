#include "i2c_bus.hpp"
#include <cstdint>
//Config Pico GPIO pins
I2C_Bus_Status pico_i2c_init(i2c_inst_t *i2c, uint baudrate, uint sda_pin, uint scl_pin){
    if(baudrate > MAX_BAUD){
        return I2C_Bus_Status::InvalidArgument;
    }

    i2c_init(i2c, baudrate);
    gpio_set_function(sda_pin, GPIO_FUNC_I2C);
    gpio_set_function(scl_pin, GPIO_FUNC_I2C);
    gpio_pull_up(sda_pin);
    gpio_pull_up(scl_pin);

    return I2C_Bus_Status::Ok;
}

// Function that Writes to register
I2C_Bus_Status write_to_imu(i2c_inst_t *i2c, uint8_t imu_address, uint8_t reg, uint8_t value, uint timeout_us){
    uint8_t buffer [2] = {reg, value};
    int ret = i2c_write_timeout_us(i2c, imu_address, buffer, 2, false, timeout_us); // Send 2 bytes.
    if(ret != 2){
        if(ret == PICO_ERROR_GENERIC){
            return I2C_Bus_Status::Nack;
        }else{
            return I2C_Bus_Status::Timeout;
        }
    }
    return I2C_Bus_Status::Ok;
}

//Function that reads to register
I2C_Bus_Status read_from_imu(i2c_inst_t *i2c, uint8_t imu_address, uint8_t reg, uint timeout_us, uint8_t *buffer, size_t len){
    
    int ret = i2c_write_timeout_us(i2c, imu_address, &reg, 1, true, timeout_us);
    if(ret != 1){
        if(ret == PICO_ERROR_GENERIC){
             return I2C_Bus_Status::Nack;
        }else{
            return I2C_Bus_Status::Timeout;
        }
    }

    int ret2 = i2c_read_timeout_us(i2c, imu_address, buffer, len, false, timeout_us);
    if(ret2 != (int)len){
        if(ret2 == PICO_ERROR_TIMEOUT){
            return I2C_Bus_Status::Timeout;
        }else{
            return I2C_Bus_Status::InvalidTransfer;
        }
    }

    return I2C_Bus_Status::Ok;

}

