#ifndef IMU_H
#define IMU_H

#include <cstdint>

#include "driver/gpio.h"
#include "driver/i2c_master.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

constexpr gpio_num_t IMU_SDA_PIN = GPIO_NUM_21;
constexpr gpio_num_t IMU_SCL_PIN = GPIO_NUM_22;

constexpr uint8_t MPU_ADDR = 0x68;
constexpr uint8_t MPU_WHO_AM_I = 0x75;
constexpr uint8_t MPU_PWR_MGMT_1 = 0x6B;
constexpr uint8_t MPU_ACCEL_CONFIG = 0x1C;
constexpr uint8_t MPU_GYRO_CONFIG = 0x1B;
constexpr uint8_t MPU_ACCEL_XOUT_H = 0x3B;

constexpr TickType_t IMU_POLL_INTERVAL = pdMS_TO_TICKS(10);
constexpr TickType_t IMU_NUDGE_REARM_INTERVAL = pdMS_TO_TICKS(400);
constexpr float IMU_NUDGE_THRESHOLD_G = 0.20f;

struct ImuData {
    float accel_x;
    float accel_y;
    float accel_z;
    float gyro_x;
    float gyro_y;
    float gyro_z;
};

void imu_config();
void imu_init();
bool imu_read(ImuData &out);
void imu_task(void *pvParameter);
bool imu_was_nudged();
void imu_debug_get(float &ax, float &ay, float &az, float &peak_dx, float &peak_dy);

#endif
