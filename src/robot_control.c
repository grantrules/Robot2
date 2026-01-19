#include "robot_control.h"
#include "servo.h"
#include "buttons.h"
#include <string.h>

#define DRIVE_SPEED 50  // Default drive speed (0-100)

// Track current button states for tank drive
static bool up_pressed = false;
static bool down_pressed = false;
static bool left_pressed = false;
static bool right_pressed = false;

static void update_servos(void)
{
    int left_speed = 0;
    int right_speed = 0;
    
    // Tank drive logic
    if (up_pressed) {
        left_speed = DRIVE_SPEED;
        right_speed = DRIVE_SPEED;
    } else if (down_pressed) {
        left_speed = -DRIVE_SPEED;
        right_speed = -DRIVE_SPEED;
    }
    
    // Apply turning
    if (left_pressed) {
        left_speed -= DRIVE_SPEED / 2;
        right_speed += DRIVE_SPEED / 2;
    } else if (right_pressed) {
        left_speed += DRIVE_SPEED / 2;
        right_speed -= DRIVE_SPEED / 2;
    }
    
    servo_set_left(left_speed);
    servo_set_right(right_speed);
}

static void on_button_event(const char *button_name, bool pressed)
{
    // Handle D-pad for driving
    if (strcmp(button_name, "UP") == 0) {
        up_pressed = pressed;
        update_servos();
    } else if (strcmp(button_name, "DOWN") == 0) {
        down_pressed = pressed;
        update_servos();
    } else if (strcmp(button_name, "LEFT") == 0) {
        left_pressed = pressed;
        update_servos();
    } else if (strcmp(button_name, "RIGHT") == 0) {
        right_pressed = pressed;
        update_servos();
    }
}

esp_err_t robot_control_init(void)
{
    // Initialize servos
    esp_err_t err = servo_init();
    if (err != ESP_OK) {
        return err;
    }
    
    // Register button callback
    button_set_callback(on_button_event);
    
    return ESP_OK;
}
