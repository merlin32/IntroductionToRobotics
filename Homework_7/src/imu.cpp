#include "imu.h"
#include "esp_err.h"
#include "esp_log.h"

#include <cmath>

static const char *TAG = "MPU6050";

static i2c_master_bus_handle_t i2c_bus = nullptr;
static i2c_master_dev_handle_t mpu_dev = nullptr;
static volatile bool nudge_detected = false;
static volatile float dbg_ax = 0.0f;
static volatile float dbg_ay = 0.0f;
static volatile float dbg_az = 0.0f;
static volatile float dbg_peak_dx = 0.0f;
static volatile float dbg_peak_dy = 0.0f;

// Write one byte to a sensor register.
static esp_err_t write_register(uint8_t reg, uint8_t value) {
    uint8_t data[2] = {reg, value};
    return i2c_master_transmit(mpu_dev, data, sizeof(data), 100);
}

// Read one or more consecutive registers.
static esp_err_t read_registers(uint8_t reg, uint8_t *data, size_t length) {
    return i2c_master_transmit_receive(mpu_dev, &reg, 1, data, length, 100);
}

// Combine two 8-bit values into one signed 16-bit value.
static int16_t combine_bytes(uint8_t high, uint8_t low) {
    return static_cast<int16_t>((static_cast<uint16_t>(high) << 8) | low);
}

void imu_config() {

    // Configure the I2C bus.
    i2c_master_bus_config_t bus_config = {};

    bus_config.i2c_port = I2C_NUM_0;
    bus_config.sda_io_num = IMU_SDA_PIN;
    bus_config.scl_io_num = IMU_SCL_PIN;
    bus_config.clk_source = I2C_CLK_SRC_DEFAULT;
    bus_config.glitch_ignore_cnt = 7;
    bus_config.flags.enable_internal_pullup = true;

    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, &i2c_bus));

    // Configure the MPU6050 as an I2C device.
    i2c_device_config_t device_config = {};

    device_config.dev_addr_length = I2C_ADDR_BIT_LEN_7;
    device_config.device_address = MPU_ADDR;
    device_config.scl_speed_hz = 100000;
    
    ESP_ERROR_CHECK(i2c_master_bus_add_device(i2c_bus, &device_config, &mpu_dev));

    ESP_LOGI(TAG, "I2C bus & MPU6050 device configured (SDA: %d, SCL: %d)",
             static_cast<int>(IMU_SDA_PIN), static_cast<int>(IMU_SCL_PIN));
}

void imu_init() {

    imu_config();

    // Check the device identity.
    uint8_t who_am_i = 0;
    esp_err_t err = read_registers(MPU_WHO_AM_I, &who_am_i, 1);
    if (err != ESP_OK || who_am_i != 0x68) {
        ESP_LOGW(TAG, "MPU6050 not detected (err=%s, WHO_AM_I=0x%02X) — continuing without IMU",
                 esp_err_to_name(err), who_am_i);
        return;
    }
    ESP_LOGI(TAG, "WHO_AM_I: 0x%02X", who_am_i);

    // Wake the MPU6050.
    ESP_ERROR_CHECK(write_register(MPU_PWR_MGMT_1, 0x00));
    vTaskDelay(pdMS_TO_TICKS(100));

    // Accelerometer: +/-2g
    ESP_ERROR_CHECK(write_register(MPU_ACCEL_CONFIG, 0x00));

    // Gyroscope: +/-250 degrees/second
    ESP_ERROR_CHECK(write_register(MPU_GYRO_CONFIG, 0x00));

    ESP_LOGI(TAG, "MPU6050 initialized");
    xTaskCreatePinnedToCore(imu_task, "IMU", 3072, nullptr, 4, nullptr, 0);
}

bool imu_read(ImuData &out) {

    // 6 bytes acceleration, 2 bytes temperature, 6 bytes gyroscope
    uint8_t data[14];
    esp_err_t result = read_registers(MPU_ACCEL_XOUT_H, data, sizeof(data));
    if (result != ESP_OK) {
        ESP_LOGW(TAG, "Failed to read IMU");
        return false;
    }

    int16_t ax = combine_bytes(data[0], data[1]);
    int16_t ay = combine_bytes(data[2], data[3]);
    int16_t az = combine_bytes(data[4], data[5]);

    // data[6] and data[7]: temperature

    int16_t gx = combine_bytes(data[8], data[9]);
    int16_t gy = combine_bytes(data[10], data[11]);
    int16_t gz = combine_bytes(data[12], data[13]);

    // Convert raw acceleration to g.
    out.accel_x = ax / 16384.0f;
    out.accel_y = ay / 16384.0f;
    out.accel_z = az / 16384.0f;

    // Convert raw angular velocity to deg/s.
    out.gyro_x = gx / 131.0f;
    out.gyro_y = gy / 131.0f;
    out.gyro_z = gz / 131.0f;

    return true;
}

void imu_task(void *pvParameter) {
    (void)pvParameter;
    ESP_LOGI(TAG, "[CORE %d] IMU task started", xPortGetCoreID());

    bool has_base = false;
    float base_x = 0.0f;
    float base_y = 0.0f;
    TickType_t last_nudge_time = 0;

    while (true) {
        ImuData sample = {};
        if (imu_read(sample)) {
            TickType_t now = xTaskGetTickCount();
            dbg_ax = sample.accel_x;
            dbg_ay = sample.accel_y;
            dbg_az = sample.accel_z;

            if (!has_base) {
                base_x = sample.accel_x;
                base_y = sample.accel_y;
                has_base = true;
            } else {
                float dx = std::fabs(sample.accel_x - base_x);
                float dy = std::fabs(sample.accel_y - base_y);

                if (dx > dbg_peak_dx) dbg_peak_dx = dx;
                if (dy > dbg_peak_dy) dbg_peak_dy = dy;

                if ((now - last_nudge_time >= IMU_NUDGE_REARM_INTERVAL) &&
                    (dx >= IMU_NUDGE_THRESHOLD_G || dy >= IMU_NUDGE_THRESHOLD_G)) {
                    nudge_detected = true;
                    last_nudge_time = now;
                    ESP_LOGI(TAG, "NUDGE DETECTED! dx=%.2fg dy=%.2fg (thr=%.2fg)",
                             dx, dy, IMU_NUDGE_THRESHOLD_G);
                }

                // Slowly track resting baseline so static tilt cancels out.
                base_x = 0.95f * base_x + 0.05f * sample.accel_x;
                base_y = 0.95f * base_y + 0.05f * sample.accel_y;
            }
        }

        vTaskDelay(IMU_POLL_INTERVAL);
    }
}

bool imu_was_nudged() {
    if (nudge_detected) {
        nudge_detected = false;
        return true;
    }
    return false;
}

void imu_debug_get(float &ax, float &ay, float &az, float &peak_dx, float &peak_dy) {
    ax = dbg_ax;
    ay = dbg_ay;
    az = dbg_az;
    peak_dx = dbg_peak_dx;
    peak_dy = dbg_peak_dy;
    dbg_peak_dx = 0.0f;
    dbg_peak_dy = 0.0f;
}
