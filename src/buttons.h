#ifndef BUTTONS_H
#define BUTTONS_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

// Button types
typedef enum {
    BTN_TYPE_BIT,      // Digital button (bit in a byte)
    BTN_TYPE_VALUE,    // D-pad value (exact byte match)
    BTN_TYPE_ANALOG    // Analog trigger (16-bit threshold)
} button_type_t;

// Button mapping structure
typedef struct {
    const char *name;
    button_type_t type;
    uint8_t byte_index;
    union {
        uint8_t bit_mask;      // For BTN_TYPE_BIT
        uint8_t value;         // For BTN_TYPE_VALUE
        uint16_t threshold;    // For BTN_TYPE_ANALOG
    };
    uint8_t byte_index2;       // Second byte for 16-bit values (analog only)
} button_map_t;

// Button event callback type
typedef void (*button_callback_t)(const char *button_name, bool pressed);

// Set callback for button events
void button_set_callback(button_callback_t callback);

// Handle button input from HID data
void handle_button_input(const uint8_t *data, size_t length);

#endif // BUTTONS_H
