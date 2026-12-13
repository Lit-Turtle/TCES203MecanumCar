// Team: Kaipo Ojas and Axel Rosales-Acoltzi
#ifndef MOTOR_H
#define MOTOR_H

#include <string>

class Motor {
private:
    std::string name;
    int speed;   // from -100 to +100
    bool enabled;
    int In1Pin;
    int In2Pin;
    int enPin;

public:
    Motor();
    Motor(const std::string& motor);
    Motor(const std::string& motor, int In1Pin, int In2Pin, int enablePin);

    void setSpeed(int newSpeed);
    int getSpeed() const;
    int getIn1Pin() const;
    int getIn2Pin() const;
    int getEnablePin() const;

    void enable();
    void disable();
    bool isEnabled() const;

    std::string getName() const;
};

#endif