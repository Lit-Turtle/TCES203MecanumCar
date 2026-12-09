# TCES 203 Mecanum Car

**Team members:** Kaipo Ojas and Axel Rosales-Acoltzi

## Compile and run (PowerShell)

From the project directory:

```powershell
New-Item -ItemType Directory -Force output | Out-Null
g++ -std=c++14 -Wall -Wextra main.cpp Car.cpp Motor.cpp Simulation.cpp -o output\main.exe
if ($LASTEXITCODE -eq 0) { .\output\main.exe }
```

## Files and usage

- `Motor.h/.cpp`, `Car.h/.cpp`, and `Camera.h` class model for the motors, car movement commands, and camera.
- `Simulation.h/.cpp` class model that tracks and print the car's position, direction on grid.
- `main.cpp` contains the menu. Enter a menu option and then a distance or angle. Left/right are strafes; rotations change the heading.

## Test scenarios

These were run in the simulator:

1. Enter `1`, `5`, `11`: forward 5 steps. Expected/observed: `(10, 5)`, North.
2. Enter `6`, `90`, `1`, `3`, `11`: rotate right, then move 3. Expected/observed: `(13, 10)`, East.
3. Enter `3`, `2`, `11`: strafe left 2 steps. Expected/observed: `(8, 10)`, North.

## Reflection

- Most challenging part: The most challenging part would be getting all our .h and .cpp class files working together without causing errors. Having a bunch of files and working alongside another teammate who is working on seperate files caused some difficulty. Using github repository helped a lot when it comes to managing and sharing work. Another difficulty would be troubleshooting the physical Pi car controller and power system to make our Pi work. 
- What we learned: Through this project we have learned a lot about how C++ programs can control physical objects and electronics that can make changes in how our physical system behave. It was a cool opporuntity to learn how the code we have learned in class can be seen making changes in real life systems.
