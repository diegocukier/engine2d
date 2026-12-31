#include <iostream>

struct Vec2 
{
    double x = 0;
    double y = 0;
};


Vec2 add(Vec2 first_vector, Vec2 second_vector){
    Vec2 sum_vector;
    sum_vector.x = first_vector.x + second_vector.x;
    sum_vector.y = first_vector.y + second_vector.y;
    return sum_vector;

}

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
    Vec2 first_vector{1,2};
    Vec2 second_vector{3,4};
    Vec2 result_vector = add(first_vector,second_vector);
    std::cout << "Position: (" << result_vector.x  << "," << result_vector.y << ")\n";


    show_simulation(2,0.1);
    show_simulation(2,0.01);
    show_simulation(2,0.001);
    return 0;
}