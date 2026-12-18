
#pragma once

#define NUM_BUTTONS 4
#define NUM_RELAYS 3

// Button levels: OFF, LOW, NORMAL, HIGH
static const int FAN_BUTTON_LEVELS[NUM_BUTTONS] = {
    0, 33, 66, 100
};

// Relay levels: LOW, NORMAL, HIGH
static const int FAN_RELAY_LEVELS[NUM_RELAYS] = {
    33, 66, 100
};

// Returns the fan level assigned to a button index.
// Returns -1 for an invalid button index.
static inline int fan_get_button_level(int index)
{
    if (index < 0 || index >= NUM_BUTTONS) {
        return -1;
    }

    return FAN_BUTTON_LEVELS[index];
}

// Returns the relay index for a fan level.
// Returns -1 if no relay corresponds to the level.
static inline int fan_get_relay_index(int level)
{
    for (int i = 0; i < NUM_RELAYS; i++) {
        if (FAN_RELAY_LEVELS[i] == level) {
            return i;
        }
    }

    return -1;
}

// Checks whether a fan level is valid.
static inline int fan_is_valid_level(int level)
{
    return level == 0 || level == 33 ||
           level == 66 || level == 100;
}
