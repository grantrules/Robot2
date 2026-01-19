#include "servo.h"
#include "driver/ledc.h"
#include "esp_log.h"

#define SERVO_LEFT_GPIO     18
#define SERVO_RIGHT_GPIO    19

#define LEDC_TIMER          LEDC_TIMER_0
#define LEDC_MODE           LEDC_LOW_SPEED_MODE
#define LEDC_LEFT_CHANNEL   LEDC_CHANNEL_0
#define LEDC_RIGHT_CHANNEL  LEDC_CHANNEL_1
#define LEDC_DUTY_RES       LEDC_TIMER_14_BIT
#define LEDC_FREQUENCY      50  // 50 Hz for servos

// Servo pulse widths in microseconds
#define SERVO_MIN_US        1000
#define SERVO_MID_US        1500
#define SERVO_MAX_US        2000

static const char *TAG = "SERVO";

// Convert microseconds to duty cycle value
static uint32_t us_to_duty(uint32_t us)
{
    // duty = (us / period_us) * max_duty
    // period_us = 1000000 / frequency = 20000 us (for 50 Hz)
    // max_duty = 2^14 = 16384
    return (us * 16384) / 20000;
}

esp_err_t servo_init(void)
{
    // Timer configuration
    ledc_timer_config_t ledc_timer = {
        .speed_mode       = LEDC_MODE,
        .timer_num        = LEDC_TIMER,
        .duty_resolution  = LEDC_DUTY_RES,
        .freq_hz          = LEDC_FREQUENCY,
        .clk_cfg          = LEDC_AUTO_CLK
    };
    esp_err_t err = ledc_timer_config(&ledc_timer);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Timer config failed: %s", esp_err_to_name(err));
        return err;
    }

    // Left servo channel
    ledc_channel_config_t left_channel = {
        .speed_mode     = LEDC_MODE,
        .channel        = LEDC_LEFT_CHANNEL,
        .timer_sel      = LEDC_TIMER,
        .intr_type      = LEDC_INTR_DISABLE,
        .gpio_num       = SERVO_LEFT_GPIO,
        .duty           = us_to_duty(SERVO_MID_US),
        .hpoint         = 0
    };
    err = ledc_channel_config(&left_channel);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Left channel config failed: %s", esp_err_to_name(err));
        return err;
    }

    // Right servo channel
    ledc_channel_config_t right_channel = {
        .speed_mode     = LEDC_MODE,
        .channel        = LEDC_RIGHT_CHANNEL,
        .timer_sel      = LEDC_TIMER,
        .intr_type      = LEDC_INTR_DISABLE,
        .gpio_num       = SERVO_RIGHT_GPIO,
        .duty           = us_to_duty(SERVO_MID_US),
        .hpoint         = 0
    };
    err = ledc_channel_config(&right_channel);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Right channel config failed: %s", esp_err_to_name(err));
        return err;
    }

    ESP_LOGI(TAG, "Servos initialized on GPIO %d (left) and %d (right)", 
             SERVO_LEFT_GPIO, SERVO_RIGHT_GPIO);
    
    return ESP_OK;
}

void servo_set_left(int speed)
{
    // Clamp speed to -100 to +100
    if (speed < -100) speed = -100;
    if (speed > 100) speed = 100;
    
    // Map speed to pulse width
    uint32_t pulse_us = SERVO_MID_US + ((speed * (SERVO_MAX_US - SERVO_MID_US)) / 100);
    
    uint32_t duty = us_to_duty(pulse_us);
    ledc_set_duty(LEDC_MODE, LEDC_LEFT_CHANNEL, duty);
    ledc_update_duty(LEDC_MODE, LEDC_LEFT_CHANNEL);
}

void servo_set_right(int speed)
{
    // Clamp speed to -100 to +100
    if (speed < -100) speed = -100;
    if (speed > 100) speed = 100;
    
    // Map speed to pulse width
    uint32_t pulse_us = SERVO_MID_US + ((speed * (SERVO_MAX_US - SERVO_MID_US)) / 100);
    
    uint32_t duty = us_to_duty(pulse_us);
    ledc_set_duty(LEDC_MODE, LEDC_RIGHT_CHANNEL, duty);
    ledc_update_duty(LEDC_MODE, LEDC_RIGHT_CHANNEL);
}

void servo_stop_all(void)
{
    servo_set_left(0);
    servo_set_right(0);
}
