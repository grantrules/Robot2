#ifndef SERVO_H
#define SERVO_H

#include "esp_err.h"

// Initialize servos
esp_err_t servo_init(void);

// Control left servo (-100 to +100, 0 = stop)
void servo_set_left(int speed);

// Control right servo (-100 to +100, 0 = stop)
void servo_set_right(int speed);

// Stop both servos
void servo_stop_all(void);

#endif // SERVO_H
