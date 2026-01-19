#include "buttons.h"
#include <stdio.h>

// Button event callback
static button_callback_t button_callback = NULL;

void button_set_callback(button_callback_t callback)
{
    button_callback = callback;
}

// Xbox Wireless Controller mapping
static const button_map_t xbox_button_map[] = {
    // D-pad (value-based on byte 12)
    {"UP",    BTN_TYPE_VALUE,  12, .value = 0x01, 0},
    {"DOWN",  BTN_TYPE_VALUE,  12, .value = 0x05, 0},
    {"LEFT",  BTN_TYPE_VALUE,  12, .value = 0x07, 0},
    {"RIGHT", BTN_TYPE_VALUE,  12, .value = 0x03, 0},
    
    // Face buttons (bit-based on byte 13)
    {"A",  BTN_TYPE_BIT, 13, .bit_mask = 0x01, 0},
    {"B",  BTN_TYPE_BIT, 13, .bit_mask = 0x02, 0},
    {"X",  BTN_TYPE_BIT, 13, .bit_mask = 0x08, 0},
    {"Y",  BTN_TYPE_BIT, 13, .bit_mask = 0x10, 0},
    {"L1", BTN_TYPE_BIT, 13, .bit_mask = 0x40, 0},
    {"R1", BTN_TYPE_BIT, 13, .bit_mask = 0x80, 0},
    
    // Analog triggers (16-bit values)
    {"L2", BTN_TYPE_ANALOG, 8,  .threshold = 0x0100, 9},
    {"R2", BTN_TYPE_ANALOG, 10, .threshold = 0x0100, 11},
};

#define NUM_BUTTONS (sizeof(xbox_button_map) / sizeof(button_map_t))

// Track button states
static bool button_states[32] = {0};

static bool get_button_state(const uint8_t *data, size_t length, const button_map_t *btn)
{
    if (btn->byte_index >= length) {
        return false;
    }
    
    switch (btn->type) {
        case BTN_TYPE_BIT:
            return (data[btn->byte_index] & btn->bit_mask) != 0;
            
        case BTN_TYPE_VALUE:
            return data[btn->byte_index] == btn->value;
            
        case BTN_TYPE_ANALOG:
            if (btn->byte_index2 >= length) return false;
            uint16_t analog_value = data[btn->byte_index] | (data[btn->byte_index2] << 8);
            return analog_value > btn->threshold;
            
        default:
            return false;
    }
}

void handle_button_input(const uint8_t *data, size_t length)
{
    for (int i = 0; i < NUM_BUTTONS; i++) {
        bool current_state = get_button_state(data, length, &xbox_button_map[i]);
        
        if (current_state != button_states[i]) {
            printf("%s %s\n", xbox_button_map[i].name, current_state ? "pressed" : "unpressed");
            button_states[i] = current_state;
            
            // Call callback if registered
            if (button_callback) {
                button_callback(xbox_button_map[i].name, current_state);
            }
        }
    }
}
