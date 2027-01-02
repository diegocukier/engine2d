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

# Session 7
02/01/2027 04:15
- Finished the boxes. They now rest flat without shaking, form a pile that stays up for at least two minutes, and the demo shows it: five boxes fall, form a pile, and a key throws another box at it.
- Started with the tests, mainly the new physics tests. The Vec2 tests still compare with results calculated by hand, because there the general rules are weaker, and a wrong function could still follow them. In a collision, there are physical quantities that do not depend on how I wrote the functions, so the tests can check general rules: the momentum, the angular momentum and the bounce given by the restitution. Each test checks one rule only, from the outside, without using the function it is testing. They took much longer than expected, more than 2 hours, but they are far stronger than what I had before this session.
- The tests also compare two Vec2 at once now, instead of axis by axis. Two vectors are equal if, drawn from the same point, their tips coincide, so it is enough to check that the distance between them is smaller than the tolerance.
- Three changes made the boxes stable. The one that helped the most was the subticks, which is also the idea I liked the most. In reality, gravity and the normal force cancel out all the time. In the simulation they take turns, so the error depends on the size of the step. Claude suggested dividing each frame into smaller steps, but we predicted that a smaller dt alone would put everything in slow motion, because each frame would advance only 1/8 of its time. My solution was to repeat the physics inside the frame, 8 times, until its time is complete, and only then draw. In the limit, with the step going to 0 and the number of subticks to infinity, the simulation would get closer and closer to continuous time.
- The name comes from CS2, a game I play, and knowing its system helped me to think about this one. They are not the same: in CS2, the subtick records the exact moment of each action between two updates of the server, while here the whole physics is calculated 8 times per frame.
- The second change was using every contact point. My first impression was that it had helped the most, because it is the one that shows on the screen: it stopped the shaking. Before, a box lying on the floor was pushed at a single corner, so it tilted to one side, then to the other, and never stopped shaking. Now each corner in contact receives its own impulse: the rotations cancel out, and the pushes add up.
- The third was the function bounce_velocity. With the contact points already there, it was more a finishing touch than a big change: gravity makes a resting box hit the floor very weakly at every step, and the restitution turned it into tiny bounces, so now very slow hits do not bounce.
- I tested each change separately, with 60 piles of 2, 3 and 5 boxes and a restitution of 0.7:

| Changes used                       | Standing after 10 s | 1 min | 2 min |
|------------------------------------|---------------------|-------|-------|
| None                               | 77%                 | 33%   | 33%   |
| Only contact points                | 100%                | 45%   | 27%   |
| Only bounce_velocity               | 67%                 | 65%   | 60%   |
| Contact points and bounce_velocity | 100%                | 42%   | 33%   |
| Only subticks                      | 100%                | 100%  | 100%  |
| All three                          | 100%                | 100%  | 100%  |

- By itself, bounce_velocity helped more than I expected, but together with the contact points the difference was small. The test only shows if a pile fell, not if the boxes shake, and that is where the contact points matter most.
- The most laborious part was the function that collides a box with a surface, which doubled from 28 to 56 lines. It needed many new ideas at once: a list of corners that changes in size, a loop that repeats the correction, and the impulse of each corner saved for the friction. Then I made the same change between two boxes. In theory, two boxes are harder than a box and a surface, because both of them move and rotate. This time it was easier, because the pattern was already there.
- It was also the most difficult part to understand, mainly because of the velocities. Each corner has four:
  - initial_velocity: how fast it arrived, before any impulse.
  - target_velocity: how fast it should leave. It comes from the initial one and the restitution.
  - current_velocity: how fast it is moving now, in the middle of the calculation. It changes all the time, because pushing one corner also moves the others.
  - missing_velocity: the target minus the current, which is what still has to be corrected. The function required_impulse turns it into an impulse.
- At first, a box that fell flat almost did not bounce. I found out why: each corner was calculated as if it hit alone, so part of its impulse went into a rotation that the other corner cancelled, and that part should have become movement. The solution came from the circles, where the program goes through all the contacts 10 times. I saw that the same idea worked for the corners: the function repeats the correction 20 times, and the missing velocity gets smaller each time. To do this, I created required_impulse, which the other impulse functions of the boxes now use too.
- What helped was the same as in the last session: slowing down. When I get several answers wrong in a row, I start to answer too fast. Before the pause, my last three answers about the design had errors in the concept, such as forgetting to subtract the current velocity. I asked Claude to go back to the beginning and explain the problem again, and two minutes later I described the whole loop correctly. Writing it still took several versions, but the mistakes became smaller, until they were a single wrong variable or the position of a line.
- In the pile, the second box is the one that moves most. My hypothesis is that it carries the most weight among the boxes that touch another box on both sides. The first one carries more, but it rests on the floor, which does not move. I have not tested it yet.
- A small change in the restitution changes the falling pile a lot, because each bounce increases the error left by the previous one. With 0.8 the boxes tilt visibly, and with 0.7 they fall almost aligned, so I started to use 0.7. For each value, I tested 11 distances between the boxes:

| Restitution | Typical max tilt | Piles standing |
|-------------|------------------|----------------|
| 0           | 0.001°           | 11 of 11       |
| 0.25        | 0.005°           | 11 of 11       |
| 0.5         | 0.3°             | 11 of 11       |
| 0.6         | 0.8°             | 11 of 11       |
| 0.7         | 2°               | 11 of 11       |
| 0.75        | 7°               | 11 of 11       |
| 0.8         | 13°              | 11 of 11       |
| 0.9         | 214°             | 2 of 11        |
| 1           | 741°             | 0 of 11        |

- A small trick I will use again: to find the smallest value in a list, start from INFINITY. Any first value is smaller, so there is no special case, and I don't need to work out the largest value it could have.
- The piles still slide very slowly and fall at some point. An idea for later, used in other engines, is to put a resting box to "sleep" until something hits it.
- Next session, the main goal will be to start the car, with a spring and a damper.