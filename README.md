# TCES 203 Mecanum Car

**Team members:** Kaipo Ojas and Axel Rosales-Acoltzi

## Compile and run (PowerShell)

From the project directory:

### Command to run Pi Controller:
```powershell
mkdir -p output
g++ -Wall -Wextra -g3 -DPI_CONTROLLER main.cpp Car.cpp Motor.cpp -lpigpio -o output/pi-controller
sudo ./output/pi-controller
```

### Command to run Main:
```powershell
New-Item -ItemType Directory -Force output | Out-Null
g++ -Wall -Wextra -g3 main.cpp Car.cpp Motor.cpp Simulation.cpp -o output\main.exe
if ($LASTEXITCODE -eq 0) { .\output\main.exe }
```

## Files and usage

- `Motor.h/.cpp`, `Car.h/.cpp`, and `Camera.h` class model for the motors, car movement commands, and camera.
- `Simulation.h/.cpp` class model that tracks and print the car's position, direction on grid.
- `main.cpp` contains the menu. Enter a menu option and then a distance or angle. Left/right are strafes. Rotations change the heading direction. Car starts heading north(90 deg) at location (0, 0)

## Test scenarios

These were run in the simulator:

1. Enter `1`, `5`, `11`: forward 5 steps. 
Expected output: `(10, 5)`, North.

2. Enter `6`, `90`, `1`, `3`, `11`: rotate right, then move 3. 
Expected output: `(13, 10)`, East.

3. Enter `3`, `2`, `11`: strafe left 2 steps. 
Expected output: `(8, 10)`, North.

## Reflection

- Most challenging part: The most challenging part would be getting all our .h and .cpp class files working together without causing errors. Having a bunch of files and working alongside another teammate who is working on seperate files caused some difficulty. Using github repository helped a lot when it comes to managing and sharing work. Another difficulty would be troubleshooting the physical Pi car controller and power system to make our Pi work. 
- What we learned: Through this project we have learned a lot about how C++ programs can control physical objects and electronics that can make changes in how our physical system behave. Even though we were not able to get the physical car working, it was a cool opporuntity to learn how the code we have learned in class and wrote could changes real life systems.
