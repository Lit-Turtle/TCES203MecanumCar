// Team: Kaipo Ojas and Axel Rosales-Acoltzi
#include "Motor.h"
#include <cstdlib>

#ifdef PI_CONTROLLER
#include <pigpio.h>
#endif

Motor::Motor() : name("unnamed"), speed(0), enabled(false), In1Pin(303), In2Pin(303), enPin(303) {
}

Motor::Motor(const std::string& motor) : name(motor), speed(0), enabled(false), In1Pin(303), In2Pin(303), enPin(303) {
}

Motor::Motor(const std::string& motor, int In1, int In2, int enablePin)
    : name(motor), speed(0), enabled(false), In1Pin(In1), In2Pin(In2), enPin(enablePin) {
#ifdef PI_CONTROLLER
    gpioSetMode(In1Pin, PI_OUTPUT);
    gpioSetMode(In2Pin, PI_OUTPUT);
    gpioSetMode(enPin, PI_OUTPUT);
#endif
}

void Motor::setSpeed(int newSpeed) {
    if (newSpeed > 100) {
        speed = 100;
    } else if (newSpeed < -100) {
        speed = -100;
    } else {
        speed = newSpeed;
    }

#ifdef PI_CONTROLLER
    if (speed > 0) {
        gpioWrite(In1Pin, 1);
        gpioWrite(In2Pin, 0);
    } else if (speed < 0) {
        gpioWrite(In1Pin, 0);
        gpioWrite(In2Pin, 1);
    } else {
        gpioWrite(In1Pin, 0);
        gpioWrite(In2Pin, 0);
    }

    gpioPWM(enPin, enabled ? abs(speed) * 255 / 100 : 0);
#endif
}
int Motor::getSpeed() const {
    return speed;
}

int Motor::getIn1Pin() const{
    return In1Pin;
}

int Motor::getIn2Pin() const{
    return In2Pin;
}

int Motor::getEnablePin() const {
    return enPin;
}

void Motor::enable() {
    enabled = true;
#ifdef PI_CONTROLLER
    gpioPWM(enPin, abs(speed) * 255 / 100);
#endif
}

void Motor::disable() {
    enabled = false;
    speed = 0;
#ifdef PI_CONTROLLER
    gpioPWM(enPin, 0);
#endif
}

bool Motor::isEnabled() const {
    return enabled;
}

std::string Motor::getName() const {
    return name;
}