#include <iostream>

const double gravity = -9.81;
double track_position(double total_time, double dt)
{
    double position = 0;
    double velocity = 0;
    for (int count_p = 0; count_p < total_time / dt; count_p++)
    {
        velocity += gravity * dt;
        position += velocity * dt;
    }
    return position;
}
double expected_position(double total_time) {
    double position = 0.5 * gravity * total_time * total_time;
    return position;
}
void show_simulation(double total_time, double dt) {
    double simulation = track_position(total_time, dt);
    double error = simulation - expected_position(total_time);
    
    std::cout << "Position: " << simulation << "m ; Error: " << error << "m\n";
}


int main()
{
    show_simulation(2,0.1);
    show_simulation(2,0.01);
    show_simulation(2,0.001);
    return 0;
}