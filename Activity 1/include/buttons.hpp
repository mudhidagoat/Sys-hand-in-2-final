#pragma once
#include "game_types.hpp"
#include "game_state.hpp"
#include <linux/gpio.h>

class Buttons {
public:
    Buttons(GameState *game);
    ~Buttons();
    Vec2 readMoveButtons();
    void buttonsThread();

private:
    void readGPIOs();

private:
    GameState *game;
    int chip_fd = -1;
    struct gpiohandle_request req_in;
    struct gpiohandle_data data_in;
    
    // Gemmer status for hver knap 1 = ikke trykket, 0 = trykket
    bool buttonLeft = 1;
    bool buttonRight = 1;
    bool buttonUp = 1;
    bool buttonDown = 1;
    bool buttonShoot = 1;
};
