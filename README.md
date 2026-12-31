# Engine 2D

My first C++ project: a 2D physics engine, built from scratch while I learn the language. The focus is on the numerical methods behind the simulation, and on checking the results against theory.

## What I have so far

From the most recent to the oldest:

### 5. Collisions between circles

<img src="docs/collisions.gif" width="400" alt="100 circles colliding and forming a pile">

At each frame, the program checks every pair of circles. If two of them are touching and moving towards each other, it applies an impulse along the line between their centres:

`j = -(1 + e) * v_n / (1/m1 + 1/m2)`

Here `e` is the coefficient of restitution, `v_n` is the relative velocity along that line, and `m1` and `m2` are the masses, taken from the area of each circle.

The circles that overlap are also pushed apart. The difficulty is that separating one pair can push a circle into its neighbour, which made the pile jitter. To reduce this, the program goes through all the contacts 10 times per frame, an idea based on the Gauss-Seidel method: start from a guess and correct it repeatedly. More iterations leave less error, but cost more time. A few circles still jitter a little.

### 4. Particles with gravity

<img src="docs/particles.gif" width="400" alt="100 particles falling and bouncing">

100 circles with random positions, sizes and speeds fall and bounce on the floor and walls. At each frame, the program updates the velocity with gravity, then the position with the new velocity, and then checks for contacts. Each bounce keeps 80% of the speed (coefficient of restitution). At this stage, the circles did not collide with each other yet.

### 3. Tests

A small program that compares each `Vec2` operation with a result I calculated by hand. It uses a tolerance, because decimal numbers are rounded in the computer.

### 2. 2D vectors

A `Vec2` type with sum, difference, scaling, dot product, length and distance.

### 1. Free fall simulation

Before drawing anything, I tested the same method, semi-implicit Euler, against the exact formula, `0.5 * g * t^2`, for a 2 s fall:

| dt (s) | Error (m) |
|--------|-----------|
| 0.1    | 0.981     |
| 0.01   | 0.0981    |
| 0.001  | 0.00981   |

A step 10 times smaller gives an error 10 times smaller, but the loop has to run 10 times more.

## Roadmap

This roadmap was suggested by Claude (AI), which I use as a tutor and code reviewer. I write the physics code myself, and Claude set up the build files.

- [x] 2D vectors with tests
- [x] Particles with gravity on screen
- [x] Collisions between circles
- [ ] Boxes with rotation and friction
- [ ] Car with spring and damper

## Build and test

Requires CMake and a C++17 compiler. The window uses [raylib](https://www.raylib.com), which CMake downloads automatically.

```
git clone https://github.com/diegocukier/engine2d.git
cd engine2d
cmake -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

To run the particles on Windows:

```
.\build\Debug\demo.exe
```

## Development log

Notes from each session are in [docs/devlog.md](docs/devlog.md).
