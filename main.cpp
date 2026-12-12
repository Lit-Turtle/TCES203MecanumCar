// Team members: Kaipo Ojas and Axel Rosales-Acoltzi
#include <limits>
#include <iostream>
#ifdef PI_CONTROLLER
#include <pigpio.h>
#endif
using namespace std;

#include "Car.h"
#ifndef PI_CONTROLLER
#include "Simulation.h"
#endif

// Interactive control mode: the user controls the car using simple commands.
void keyboardControl(MecanumCar& car)
{
    char cmd = ' ';
    double value = 0.0;

    while (true) {

        std::cout << "Commands:\n";
        std::cout << "  w d  : move forward   by d units\n";
        std::cout << "  s d  : move backward  by d units\n";
        std::cout << "  a d  : turn left    by d units\n";
        std::cout << "  d d  : turn right   by d units\n";
        std::cout << "  q a  : rotate left    by a degrees\n";
        std::cout << "  e a  : rotate right   by a degrees\n";
        std::cout << "  c    : toggle camera on/off\n";
        std::cout << "  x    : stop all motors\n";
        std::cout << "  z    : quit\n\n";

        std::cout << "Enter command: ";
        std::cin >> cmd;

        if (!std::cin) {
            car.stopAllMotors();
            return;
        }

        if (cmd == 'z') {
            car.stopAllMotors();
            break;
        }

        if (cmd == 'c') {
            if (car.getSnapshot().cameraStreaming) {
                car.cameraOff();
            } else {
                car.cameraOn();
            }
            continue;
        }

        if (cmd == 'x') {
            car.stopAllMotors();
            continue;
        }

        if (cmd != 'w' && cmd != 's' && cmd != 'a' &&
            cmd != 'd' && cmd != 'q' && cmd != 'e') {
            std::cout << "Unknown command.\n";
            continue;
        }

        std::cout << "Enter value: ";
        bool validValue = false;
        do {
            if (std::cin >> value) {
                validValue = true;
            } else {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Please enter a number: ";
            }
        } while (!validValue);

        switch (cmd) {
        case 'w':
            car.moveForward(value);
            break;
        case 's':
            car.moveBackward(value);
            break;
        case 'a':
            car.turnLeft(value);
            break;
        case 'd':
            car.turnRight(value);
            break;
        case 'q':
            car.rotateLeft(value);
            break;
        case 'e':
            car.rotateRight(value);
            break;
        default:
            std::cout << "Unknown command.\n";
            break;
        }
    }
}

int main() {
#ifdef PI_CONTROLLER
    int checkStatus = gpioInitialise();
    if (checkStatus == -1)
        return 1;
#endif
    MecanumCar car;
#ifndef PI_CONTROLLER
    Simulator simulator(21);
#endif

    int choice;
    bool validInput;
    int maxChoice = 11;
#ifndef PI_CONTROLLER
    maxChoice = 10;
#endif

    bool quit = false;
    while(!quit) {
        validInput = false;
        do {
            cout << "=== Mecanum Car Menu ===" << endl;
            cout << "1) Move Forward" << endl;
            cout << "2) Move Backward" << endl;
            cout << "3) Strafe Left" << endl;
            cout << "4) Strafe Right" << endl;
            cout << "5) Rotate Left" << endl;
            cout << "6) Rotate Right" << endl;
            cout << "7) Stop" << endl;
#ifdef PI_CONTROLLER
            cout << "8) Wired Keyboard Control" << endl; //Need to be implemented
            cout << "9) WiFi Control" << endl; //Needs to be implemented
            cout << "10) Autonomous Loop Around Desk" << endl; //Needs to be implemented
            cout << "11) Quit" << endl;
#else
            cout << "8) Toggle Camera Streaming" << endl;
            cout << "9) Capture Camera Frame" << endl;
            cout << "10) Quit" << endl;
#endif
            cout << "Choice #: ";

            if (cin >> choice) {
                if (choice < 1 || choice > maxChoice) {
                    cout << "Invalid choice. Enter an integer from the given options." << endl;

                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                } else {
                    validInput = true;
                }
            } else {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Please enter an integer." << endl;
            }
        } while (!validInput);

        switch(choice) {
            case 1: { //Move Forward
                double distanceForward;
                bool valid = false;
                do {
                    cout << "Distance to move forward: ";
                    if (cin >> distanceForward) {
                        valid = true;
                    } else {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Please enter a number." << endl;
                    }
                } while (!valid);
                car.moveForward(distanceForward);
#ifndef PI_CONTROLLER
                simulator.updatePosition(MovementCommand::MoveForward, static_cast<int>(distanceForward));
#endif
                if (car.getSnapshot().cameraStreaming)
                    car.captureFrame();
                break;
            }
            case 2: { //Move Backward
                double distanceBack;
                bool valid = false;
                do {
                    cout << "Distance to move backward: ";
                    if (cin >> distanceBack) {
                        valid = true;
                    } else {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Please enter a number." << endl;
                    }
                } while (!valid);
                car.moveBackward(distanceBack);
#ifndef PI_CONTROLLER
                simulator.updatePosition(MovementCommand::MoveBackward, static_cast<int>(distanceBack));
#endif
                break;
            }
            case 3: { //Turn Left
                double distanceSL;
                bool valid = false;
                do {
                    cout << "Distance to strafe left: ";
                    if (cin >> distanceSL) {
                        valid = true;
                    } else {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Please enter a number." << endl;
                    }
                } while (!valid);
                car.turnLeft(distanceSL);
 #ifndef PI_CONTROLLER
                simulator.updatePosition(MovementCommand::TurnLeft, static_cast<int>(distanceSL));
 #endif
                break;
            }
            case 4: { //Turn Right
                double distanceSR;
                bool valid = false;
                do {
                    cout << "Distance to strafe right: ";
                    if (cin >> distanceSR) {
                        valid = true;
                    } else {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Please enter a number." << endl;
                    }
                } while (!valid);
                car.turnRight(distanceSR);
 #ifndef PI_CONTROLLER
                simulator.updatePosition(MovementCommand::TurnRight, static_cast<int>(distanceSR));
 #endif
                break;
            }
            case 5: { //Rotate Left
                double degreeRL;
                bool valid = false;
                do {
                    cout << "Angle to rotate left: ";
                    if (cin >> degreeRL) {
                        valid = true;
                    } else {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Please enter a number." << endl;
                    }
                } while (!valid);
                car.rotateLeft(degreeRL);
#ifndef PI_CONTROLLER
                simulator.updatePosition(MovementCommand::RotateLeft, static_cast<int>(degreeRL));
#endif
                break;
            }
            case 6: { //Rotate Right
                double degreeRR;
                bool valid = false;
                do {
                    cout << "Angle to rotate right: ";
                    if (cin >> degreeRR) {
                        valid = true;
                    } else {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Please enter a number." << endl;
                    }
                } while (!valid);
                car.rotateRight(degreeRR);
#ifndef PI_CONTROLLER
                simulator.updatePosition(MovementCommand::RotateRight, static_cast<int>(degreeRR));
#endif
                break;
            }
            case 7: //Stop
                car.stopAllMotors();
#ifndef PI_CONTROLLER
                simulator.updatePosition(MovementCommand::Stop, 0);
#endif
                break;
#ifndef PI_CONTROLLER
            case 8:
                if (car.getSnapshot().cameraStreaming) {
                    car.cameraOff();
                    cout << "Camera streaming stopped." << endl;
                } else {
                    car.cameraOn();
                    cout << "Camera streaming started." << endl;
                }
                break;
            case 9:
                car.captureFrame();
                break;
            case 10:
                quit = true;
                break;
#else
            case 8: //Keyboard control
                keyboardControl(car);
                break;
            case 9: //Wifi Control
                break;
            case 10: //Autonomous Desk Movement
                car.moveForward(500);
                car.rotateLeft(90.0);
                car.moveForward(200);
                car.rotateLeft(90.0);
                car.moveForward(600);
                car.rotateLeft(90.0);
                car.moveForward(200);
                car.rotateLeft(90.0);
                car.moveForward(50);
#ifndef PI_CONTROLLER
                simulator.updatePosition(MovementCommand::MoveForward, 500);
                simulator.updatePosition(MovementCommand::RotateLeft, 90);
                simulator.updatePosition(MovementCommand::MoveForward, 200);
                simulator.updatePosition(MovementCommand::RotateLeft, 90);
                simulator.updatePosition(MovementCommand::MoveForward, 600);
                simulator.updatePosition(MovementCommand::RotateLeft, 90);
                simulator.updatePosition(MovementCommand::MoveForward, 200);
                simulator.updatePosition(MovementCommand::RotateLeft, 90);
                simulator.updatePosition(MovementCommand::MoveForward, 50);
#endif
                break;
#endif
            default: //Quit
                quit = true;
                break;
        }
    }
#ifdef PI_CONTROLLER
    gpioTerminate();
#endif

    return 0;
}