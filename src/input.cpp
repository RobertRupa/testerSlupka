#include "input.h"

struct ButtonState {
    uint32_t last_time = 0;
    bool last_read = HIGH;
    bool stable_state = HIGH;
};

static ButtonState states[4];

static int idx(Button b) {
    return b - 10;
}

void input_init()
{
    for (int i = 0; i < 4; i++) {
        pinMode(10 + i, INPUT_PULLUP);
    }
}

bool button_pressed(Button b)
{
    return digitalRead(b) == LOW;
}

// debounce + edge detect
bool button_clicked(Button b)
{
    int i = idx(b);

    bool read = digitalRead(b);
    uint32_t now = millis();

    if (read != states[i].last_read) {
        states[i].last_time = now;
        states[i].last_read = read;
    }

    if ((now - states[i].last_time) > 30) { // debounce 30ms
        if (states[i].stable_state != read) {
            states[i].stable_state = read;

            // detect falling edge (press)
            if (read == LOW) {
                return true;
            }
        }
    }

    return false;
}