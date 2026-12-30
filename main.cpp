#include <iostream>

const double gravity = -9.81;
void track_position(double total_time, double dt)
{
    double position = 0;
    double velocity = 0;
    for (int count_p = 0; count_p < total_time / dt; count_p++)
    {
        velocity += gravity * dt;
        position += velocity * dt;
    }
    double error = position - 0.5 * gravity * total_time * total_time;
    ;
    std::cout << "Position: " << position << "m ; " << "Error: " << error << "m\n";
}
int main()
{
    track_position(2, 0.1);
    track_position(2, 0.01);
    track_position(2, 0.001);
    return 0;
}