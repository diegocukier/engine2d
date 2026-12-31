# Session 1
30/12/2026 13:30
- Created a basic simulation that calculates the position of an object in free fall, given the total time of the trajectory and a chosen value for dt, using numerical integration (semi-implicit Euler).
- Split the simulation into three different functions: one to simulate given a dt, one to calculate the exact value, and one to calculate the error and show the results.
- This session had two main insights. First, as expected, the position error decreases proportionally to dt: for a 2 s fall, it was 0.981 m with dt = 0.1, 0.0981 m with dt = 0.01 and 0.00981 m with dt = 0.001. The trade-off is that a smaller dt uses more computational power, as the for-loop runs more times.
- Second, with dt = 0.001 the final velocity was higher than expected by exactly gravity * dt, which meant one extra run of the loop. The cause was using a double to control the loop: the floating-point error accumulated at each run, so the loop stopped one step late. To solve it, I started to condition the for-loop on an integer count. This removed the extra step, but not the error of the method itself, which only decreases with a smaller dt.
- Next session, the main goal will be to transform the simulation from 1D to 2D.

# Session 2
31/12/2026 02:20
- The goal of this session was to start moving from 1D to 2D, so I began using vectors. I created Vec2, a type that stores x and y together, with sum, difference, scaling, dot product, length and distance.
- The first problem was that C++ does not support operations between vectors, because Vec2 is a type I created. At first I wrote functions such as add and scale, and then I turned them into the operators +, - and *, so the code looks like the equations on paper.
- The hardest part was the tests, mainly making them work with doubles. The distance test failed even though the number on the screen was the one I expected: the screen rounds the square root of 8 to 2.82843, but the variable keeps more digits. The solution was to stop using == and check if the error is smaller than a tolerance.
- I also replaced the repeated if/else of each test with a single check function, and moved Vec2 to its own file, so that the main program and the tests can both use it.
- Claude set up CMake and GitHub Actions, so the tests now run on Windows and Linux at every push.
- Next session, the main goal will be to use Vec2 in the simulation and show particles falling on screen.

# Session 3
31/12/2026 05:01
- Created a 2D simulation, going from one circle to 100. Claude installed raylib to show it graphically. Then I started by drawing a circle, added the physics and the collisions with the floor and walls, and lastly made a random circle generator to fit 100 different circles into the simulation.
- One thing that had to be carefully considered is that raylib, the graphics library, uses a different coordinate system: the origin is at the top left, and the y-axis is positive towards the floor. This forced me to adapt part of the drawing, while the physics kept y pointing up.
- The hardest part was creating the Circle struct and generating the circles randomly, as pure coding is still my main weakness. Physics-wise, there weren't many issues.
- Next session, the main goal will be to make the circles collide with each other, using impulse.

# Session 4
31/12/2026 07:32
- Made the circles collide with each other. The program checks each pair of circles, finds which ones are touching, and applies an impulse to change their velocities.
- The most laborious part was calculating the impulse. It is pure physics, but it needed several functions and variables: the normal between the circles, the velocity along it, the masses and the restitution.
- The most complex part was understanding why the pile of circles was jittering. In reality time is continuous, but the simulation runs in discrete frames. The circles overlap a little at each frame and have to be pushed apart, but separating one pair can push a circle into its neighbour, so there is always some error left.
- The solution was based on Gauss-Seidel, a numerical method for solving systems: it starts from a guess and corrects it many times, getting closer to the solution, a bit like a Taylor series gets closer with more terms. Now each frame moves the circles once, but corrects the contacts 10 times. With 50 iterations the jitter was even smaller, but the fps dropped a lot.
- A few circles still jitter. With restitution = 0 it almost disappeared, so the main cause left seems to be tiny bounces: gravity pulls the circles down at every frame and the restitution pushes them back up. I decided to leave it for now.
- Next session, the main goal will be to start with boxes, including rotation.