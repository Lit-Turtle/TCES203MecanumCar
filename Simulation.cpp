// Team: Kaipo Ojas and Axel Rosales-Acoltzi
#include <iostream>
#include "Simulation.h"

Simulator::Simulator(int size) {
    x = size / 2;
    y = size / 2;
    direction = 90;
    gridSize = size;

    grid = new int*[gridSize];

    for (int i = 0; i < gridSize; i++) {
        grid[i] = new int[gridSize];

        for (int j = 0; j < gridSize; j++) {
            grid[i][j] = 0;
        }
    }

    grid[y][x] = 1;
}

Simulator::~Simulator() {
    for (int i = 0; i < gridSize; i++) {
        delete[] grid[i];
    }

    delete[] grid;
}

void Simulator::updatePosition(MovementCommand cmd, int distance) {
    grid[y][x] = 0;
    const int moveX[] = {0, 1, 1, 1, 0, -1, -1, -1};
    const int moveY[] = {-1, -1, 0, 1, 1, 1, 0, -1};
    const int compassAngle = (90 - direction + 360) % 360;
    const int movementDirection = ((compassAngle + 22) / 45) % 8;

    switch (cmd) {
        case MovementCommand::MoveForward:
            x += moveX[movementDirection] * distance;
            y += moveY[movementDirection] * distance;
            break;

        case MovementCommand::MoveBackward:
            x -= moveX[movementDirection] * distance;
            y -= moveY[movementDirection] * distance;
            break;

        case MovementCommand::TurnLeft:
            x += moveY[movementDirection] * distance;
            y -= moveX[movementDirection] * distance;
            break;

        case MovementCommand::TurnRight:
            x -= moveY[movementDirection] * distance;
            y += moveX[movementDirection] * distance;
            break;

        case MovementCommand::RotateLeft:
            turnDirection(distance);
            break;

        case MovementCommand::RotateRight:
            turnDirection(-distance);
            break;

        case MovementCommand::Stop:
            break;
    }

    if (x < 0) x = 0;
    if (x >= gridSize) x = gridSize - 1;
    if (y < 0) y = 0;
    if (y >= gridSize) y = gridSize - 1;

    grid[y][x] = 1;

    printState();
}

void Simulator::turnDirection(int amount) {
    direction = (direction + amount) % 360;
    if (direction < 0)
        direction += 360;
}

void Simulator::printState() const {




    std::cout << "Car Position: (" << x << ", " << y << ")" << std::endl;

    std::cout << "Car Direction: ";

    const char* directions[] = {
        "North", "North-East", "East", "South-East",
        "South", "South-West", "West", "North-West"
    };
    const int compassAngle = (90 - direction + 360) % 360;
    const int compassDirection = ((compassAngle + 22) / 45) % 8;
    std::cout << directions[compassDirection] << " (" << direction << " deg)";

    std::cout << std::endl;

    std::cout << "\nGrid Map:\n";

    for (int i = 0; i < gridSize; i++) {
        for (int j = 0; j < gridSize; j++) {
            std::cout << grid[i][j] << " ";
        }

        std::cout << std::endl;
    }
}

void MecanumCar::applyCommand(MovementCommand cmd, double value) {
    switch (cmd) {
        case MovementCommand::MoveForward:
            moveForward(value);
            break;
        case MovementCommand::MoveBackward:
            moveBackward(value);
            break;
        case MovementCommand::TurnLeft:
            turnLeft(value);
            break;
        case MovementCommand::TurnRight:
            turnRight(value);
            break;
        case MovementCommand::RotateLeft:
            rotateLeft(value);
            break;
        case MovementCommand::RotateRight:
            rotateRight(value);
            break;
        case MovementCommand::Stop:
        default:
            stopAllMotors();
            break;
    }

}