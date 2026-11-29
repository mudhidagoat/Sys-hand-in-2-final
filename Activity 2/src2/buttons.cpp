#include "buttons.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <thread>
#include <chrono>
#include <iostream>

/* Buttons Layout
 *                     0
 * 5  4              3   2
 *                     1
 */

/* GPIOs
 *                     12
 * 27  22            5    6
 *                     16
 */

/* Buttons are ACTIVE LOW */

Buttons::Buttons(GameState *game): game(game)
{
        /* TODO: Request GPIO inputs
     * 1) Open gpio device
     * 2) Request inputs (IOCTL)
     */
    // Åbner GPIO chip device for læsning
    chip_fd = open("/dev/gpiochip0", O_RDONLY);
    if (chip_fd < 0) {
        perror("Failed to open /dev/gpiochip0");
        return;
    }

    // Indstiller hvilke GPIO pins der bruges til hvilke knapper
    req_in.lineoffsets[0] = 5;   // SW3 = LEFT
    req_in.lineoffsets[1] = 6;   // SW2 = RIGHT
    req_in.lineoffsets[2] = 12;  // SW0 = UP
    req_in.lineoffsets[3] = 16;  // SW1 = DOWN
    req_in.lineoffsets[4] = 27;  // SW5 = SHOOT
    req_in.lines = 5;
    req_in.flags = GPIOHANDLE_REQUEST_INPUT;
    strcpy(req_in.consumer_label, "space_shooter_buttons");

    // Forsøger at anmode om GPIO linjerne med IOCTL
    if (ioctl(chip_fd, GPIO_GET_LINEHANDLE_IOCTL, &req_in) < 0) {
        perror("Failed to request GPIO lines");
        close(chip_fd);
        chip_fd = -1;
    }
}

Buttons::~Buttons()
{
    /* TODO: Release GPIO inputs
     * 1) Close File descriptors (x2)
     */
    // Lukker Filbeskrivelser for både GPIO linjer og chip device
    if (req_in.fd >= 0) close(req_in.fd);
    if (chip_fd >= 0) close(chip_fd);
}

Vec2 Buttons::readMoveButtons()
{
    /* TODO: ReadMoveButtons
     * returns latest value of move buttons:
     * - up: {0, -1}
     * - down {0, 1}
     * - left: {-1 ,0}
     * - right: {1, 0}
     * - None pressed: {0, 0}
     */
    // Opdaterer knap status fra hardware og udregner bevægelse
    readGPIOs();
    int horizontal = 0;
    int vertical = 0;
    if (buttonLeft == 0) horizontal = -1;
    if (buttonRight == 0) horizontal = 1;
    if (buttonUp == 0) vertical = -1;
    if (buttonDown == 0) vertical = 1;
    return {horizontal, vertical};
}

class EdgeDetector{
private:
    int lastValue = 1;
public:
    EdgeDetector(int initialValue) : lastValue(initialValue) {};
    bool valueChanged(int value)
    {
        bool falling = (value != lastValue && value == 0);
        lastValue = value;
        return falling;
    }
};

void Buttons::buttonsThread()
{
    EdgeDetector shootEdge(1);
    while (game->running)
    {
        /* TODO: Buttons Thread
         * 1) Run loop at fixed update speed @ 25 ms
         * 2) Update GPIO input data buffer
         * 3) Notify if shoot button has changed
         */
        // Overvåger knapper og detekterer når shottbutton trykkes
        readGPIOs();
        if (shootEdge.valueChanged(buttonShoot)) {
            std::unique_lock<std::mutex> lk(game->gameMutex);
            game->shootButton_flag = true;
            game->shootButton_cv.notify_one();
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(25));
    }
}

void Buttons::readGPIOs()
{
    /* TODO: Read GPIOs
     * 1) Update input data buffer with current GPIO state
     */
    // Opdaterer interne tilstande med nuværende knapstatus fra hardware
    if (req_in.fd < 0) return;
    if (ioctl(req_in.fd, GPIOHANDLE_GET_LINE_VALUES_IOCTL, &data_in) < 0) {
        perror("Failed to read GPIO values");
        return;
    }

    buttonLeft  = data_in.values[0]; // SW3 (GPIO 5)
    buttonRight = data_in.values[1]; // SW2 (GPIO 6)
    buttonUp    = data_in.values[2]; // SW0 (GPIO 12)
    buttonDown  = data_in.values[3]; // SW1 (GPIO 16)
    buttonShoot = data_in.values[4]; // SW5 (GPIO 27)
}
