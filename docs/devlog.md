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

# Session 5
31/12/2026 17:40
- Improved the boxes. Now they rotate correctly when they hit something, collide with the floor and the walls with friction, and collide with each other, exchanging momentum.
- The most laborious part was making two boxes collide with each other. I wanted circles and boxes to follow the same structure, so I had to redo many things in the circles to match the boxes. Boxes also rotate, which adds a whole part to the calculation that did not exist with the circles.
- The most difficult part to understand was the impulse formula with rotation. It has many terms, and some of them depend on functions that are used inside other functions. For example, it uses the cross product between the lever arm and the normal, squared and divided by the moment of inertia, and also the dot product between the normal and the velocity of the contact point, which already includes the rotation. The solution was to look at the code again and split the formula into smaller functions and variables with clear names, like rotation_effect and total_mobility. Now the impulse can be read in three steps.
- At one point the box simply flew away. The cause was a + in the place of a * in the cross product. It is the kind of mistake I would recognize as soon as I saw it, but it is hard to find in the middle of the code. Claude helped me find it much faster, so its help was not only in refactoring, but also in understanding why something breaks.
- An idea I liked: to know if a point is inside a rotated box, I don't need to deal with the angle. The dot product of the point with the two axes of the box gives its position as the box "sees" it, and from there the box is straight again. Then it is enough to compare with half of the width and half of the height.
- There is still no friction between two boxes, so one slides over the other.
- Next session, the main goal will be to finish this stage, with the friction between boxes and a stable stack. It will probably take two sessions.

# Session 6
01/01/2027 03:04
- Turned the physics into a library. First, I gave the circles the same structure as the boxes, already thinking about the library. This makes it more intuitive to use, not only for me but for anyone else, and easier to extend. To add air resistance, for example, each shape would need its own calculation, but everything around it already follows the same pattern.
- Then I moved all the physics from demo.cpp to physics.h, divided into three groups: physics, which calculates quantities; contact, which finds if the shapes touch, where and how deep; and action, which moves and changes the shapes. This was the highlight of the session, because it made the code clearer and everything after it faster.
- A key part of this structure is Contact, a struct I had created for the boxes and now also use for the circles. It returns three things together: if the shapes touch, how deep and in which direction. This way, the collision asks only once and has all it needs, instead of calling several functions, and it works the same way for both shapes.
- dt is now a parameter of the function that moves the shapes, so the physics no longer depends on the fps of the window, and each program can choose its own. A small and fast object, for example, could move in more and smaller steps, so that it does not go through a wall between two frames.
- Created random_circles, which replaced a loose for-loop that needed a comment to be understood. At first the circles were the same every time I opened the program. Random numbers in a computer come from a formula that starts from a number, called the seed, and raylib only sets a different seed when InitWindow is called. My function ran before it, so it always used the same default seed. The solution was to create the window first.
- Added friction between boxes, and it worked as I predicted: with friction, a small box sliding on a larger one stops; without it, the box crosses to the other side and falls. It took much less time than planned, as a direct result of the organization.
- The most laborious part was organizing. Moving the code was mechanical, but deciding how to divide it, why, and how to describe each group took a long discussion with Claude.
- The most complex part was the concept of friction. I started by thinking about the box on top and gravity, but friction acts against the sliding between the two boxes, and on both of them, in opposite directions. What helped was slowing down, because I was more focused on getting to the next step than on understanding this one. Looking at the friction with the floor, which I had already written, also helped.
- An idea I liked: when similar functions have the same structure, writing a new one is simple. The theory stays the same, and what changes is who takes part in it.
- The boxes still shake, because each contact uses only one point.
- Next session, the main goal will be to improve the stability, with two contact points and a stack that stays up. After that, I want to focus more on testing the physics.