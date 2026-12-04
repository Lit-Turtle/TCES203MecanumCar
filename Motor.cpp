#include "Motor.h"
#include <pigpio.h>
#include <cstdlib>

Motor::Motor() : name("unnamed"), In1Pin(303), In2Pin(303), enPin(303), speed(0), enabled(false) {
}

Motor::Motor(const std::string& motor, int In1, int In2, int enablePin) : name(motor), In1Pin(In1), In2Pin(In2), enPin(enablePin), speed(0), enabled(false) {
    
    gpioSetMode(In1Pin, PI_OUTPUT);
    gpioSetMode(In2Pin, PI_OUTPUT);
    gpioSetMode(enPin, PI_OUTPUT);
}

void Motor::setSpeed(int newSpeed) {
    if (newSpeed > 100) {
        speed = 100;
    } else if (newSpeed < -100) {
        speed = -100;
    } else {
        speed = newSpeed;
    }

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
    gpioPWM(enPin, abs(speed) * 255 / 100);
}

void Motor::disable() {
    enabled = false;
    speed = 0;
    gpioPWM(enPin, 0);
}

bool Motor::isEnabled() const {
    return enabled;
}

std::string Motor::getName() const {
    return name;
}