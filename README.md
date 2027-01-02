# Engine 2D

My first C++ project: a 2D physics engine, built from scratch while I learn the language. The focus is on the numerical methods behind the simulation, and on checking the results against theory.

## What I have so far

From the most recent to the oldest:

### 6. Boxes with rotation and friction

<img src="docs/boxes.gif" width="400" alt="Five boxes fall and form a pile, and then a sixth box is thrown at it">

Boxes fall, rotate, and collide with the floor, the walls and each other, with friction. They form a pile, which stays up until a key is pressed to throw another box at it.

To find out if two boxes are touching, I used the separating axis theorem, from convex geometry: if two convex shapes do not touch, there is always a direction from which a gap between them can be seen. The program projects the two boxes on an axis, like a shadow on a wall, and measures how much the shadows overlap. It repeats this for four axes, the two directions of each box. If there is a gap on any of them, the boxes are not touching. If there is no gap, the axis with the smallest overlap gives the direction and the distance to separate them. The animation helps to visualize the idea:

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/box-directions-dark.gif">
  <img src="docs/box-directions-light.gif" width="600" alt="The shadows of two boxes, seen from four directions. A gap in one direction means that they are not touching. When they overlap in all four, they are touching">
</picture>

The impulse follows the same idea as the circles, but now the contact point matters. If the line of the impulse passes through the centre of the box, the box only changes its velocity. If it passes to the side, the box also rotates:

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/box-rotation-dark.svg">
  <img src="docs/box-rotation-light.svg" width="680" alt="An impulse through the centre of the box does not rotate it, and an impulse to the side does">
</picture>

What makes a box rotate is the moment (torque): the cross product between the lever arm, from the centre to the contact point, and the force. In a collision, the force acts for a very short time, so the program uses the moment of the impulse, which changes the angular velocity:

`change in angular_velocity = cross_product(lever_arm, impulse) / moment_of_inertia`

If the line of the impulse passes through the centre, the lever arm is parallel to it, the cross product is zero, and the box does not rotate.

So the formula needs to include the rotation, with two new quantities:

- `rotation_effect` is how easily an impulse at that point makes the box rotate. It is zero when the impulse passes through the centre, and grows as it moves away from it, like pushing a door far from the hinge. It is the cross product between the lever arm and the direction of the impulse, squared and divided by the moment of inertia.
- `total_mobility` is how easily the two boxes change their velocity at the contact point, by moving and by rotating. The higher it is, the smaller the impulse needed.

`total_mobility = 1/mass_1 + rotation_effect_1 + 1/mass_2 + rotation_effect_2`

`impulse = -(1 + restitution) * separating_velocity / total_mobility`

Friction is a second impulse, along the surface of contact, against the sliding and in opposite directions on the two boxes. In reality, the normal force and friction act together, all the time. In the simulation, time advances in steps, so each one becomes an impulse, and the normal impulse is calculated first, because friction depends on it: the harder two surfaces are pressed together, the more friction they can have. That is why its limit is `friction * impulse`. Below the limit, friction stops the sliding. Above it, the box keeps sliding, only slower.

The hardest part was making a pile stay up. Three changes helped, and the first one was decisive:

- **Smaller time steps.** Each frame is divided into 8 steps (`subticks`), so gravity and the contacts take turns more often and leave less error. By itself, this change already kept all the test piles standing for 2 minutes.
- **Every contact point counts.** With a single point, a resting box tilted to one side and then to the other. Now each corner in contact receives its own impulse, so the rotations cancel out and the box rests flat.
- **Very slow hits do not bounce.** Even when a box is resting, gravity pulls it down a little at every step, and the program sees this as a very weak hit. With the restitution, each one became a tiny bounce, and the pile never settled. Now a hit slower than about 33 pixels per second, the speed of a fall of only 1 pixel, does not bounce.

I simulated 60 piles of 2, 3 and 5 boxes, with different misalignments, before and after adding the smaller time steps and the rule for slow hits. Every contact point already counted in both:

| Piles still standing after | 1 min | 2 min | 5 min | 10 min | First fall          |
|----------------------------|-------|-------|-------|--------|---------------------|
| Before                     | 45%   | 27%   | 27%   | 27%    | 22 s, with 2 boxes  |
| After                      | 100%  | 100%  | 73%   | 37%    | 164 s, with 5 boxes |

The boxes still slide sideways very slowly, because a small error is left at each step and accumulates. So almost every pile falls at some point, usually sooner if it is taller: a straight one of 10 boxes fell after 191 s, and one of 15 after only 21 s. A taller pile has more contacts, each one with its own error, and the lower boxes carry more weight.

### 5. Collisions between circles

<img src="docs/collisions.gif" width="400" alt="100 circles colliding and forming a pile">

At each frame, the program checks every pair of circles. If two of them are touching and moving towards each other, it applies an impulse, which is a sudden change in momentum (mass times velocity). It has the same size for both circles and opposite directions, along the line between their centres:

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/circle-overlap-dark.svg">
  <img src="docs/circle-overlap-light.svg" width="680" alt="Left: two circles overlap when the distance between their centres is smaller than the sum of the radii. Right: equal and opposite impulses push them apart">
</picture>

`impulse = -(1 + restitution) * separating_velocity / (1/mass_1 + 1/mass_2)`

Here `restitution` is the coefficient of restitution, `separating_velocity` is the relative velocity along the line between the centres, and the masses are taken from the area of each circle.

The circles are also moved apart by the size of the overlap, which is the sum of the two radii minus the distance between the centres. The difficulty is that separating one pair can push a circle into its neighbour, which made the pile jitter. To reduce this, the program goes through all the contacts 10 times before drawing each frame, an idea based on the Gauss-Seidel method: start from a guess and correct it repeatedly. More iterations leave less error, but cost more time. At this stage, a few circles still jittered a little.

### 4. Particles with gravity

<img src="docs/particles.gif" width="400" alt="100 particles falling and bouncing">

100 circles with random positions, sizes and speeds fall and bounce on the floor and walls. At each frame, the program updates the velocity with gravity, then the position with the new velocity, and then checks for contacts. At this stage, each bounce kept 80% of the speed (coefficient of restitution), and the circles did not collide with each other yet.

### 3. Tests

A small program with 17 checks. The first ones compare each `Vec2` operation with a result I calculated by hand. The others, added together with the boxes, collide two shapes and check the conservation laws and the bounce:

- the total momentum is the same before and after the collision;
- the total angular momentum is also the same, for boxes;
- the shapes separate with the speed given by the restitution.

The comparisons use a tolerance, for two reasons: a `double` keeps only about 15 to 17 significant digits, so most decimal numbers are already rounded when they are stored, and I wrote some of the expected values by hand with fewer digits. The bounce between boxes allows 1%, because it is calculated by iterations, which only get close to the exact value.

### 2. 2D vectors

A `Vec2` type with sum, difference, scaling, dot product, cross product, length and distance.

### 1. Free fall simulation

Before drawing anything, I tested the same method, semi-implicit Euler, against the exact formula, `0.5 * g * t^2`, for a 2 s fall:

| dt (s) | Error (m) |
|--------|-----------|
| 0.1    | 0.981     |
| 0.01   | 0.0981    |
| 0.001  | 0.00981   |

A step 10 times smaller gives an error 10 times smaller, but the loop has to run 10 times more.

## Roadmap

I made the design decisions and wrote all the engine code myself. Claude (AI) is my tutor and code reviewer: it asks questions, gives hints and points out mistakes. It also suggested this roadmap, set up the build files and helped write the code comments and the documentation.

- [x] 2D vectors with tests
- [x] Particles with gravity on screen
- [x] Collisions between circles
- [x] Boxes with rotation and friction
- [ ] Car with spring and damper

## Build and test

Requires CMake and a C++17 compiler. The window uses [raylib](https://www.raylib.com), which CMake downloads automatically.

```
git clone https://github.com/diegocukier/engine2d.git
cd engine2d
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

To run the demo on Windows:

```
.\build\Release\demo.exe
```

Press space to throw a box at the pile. Use Release, because in Debug the compiler does not optimize the code: each frame takes longer to calculate than the time it has on screen, and the demo runs in slow motion.

## Development log

Notes from each session are in [docs/devlog.md](docs/devlog.md).
