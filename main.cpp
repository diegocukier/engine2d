#include <iostream>
#include "Vec2.h"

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
    Vec2 sum_vector = first_vector + second_vector;
    Vec2 subtract_vector = first_vector - second_vector;
    Vec2 scaled_vector = 3.2 * first_vector;
    Vec2 scaled_vector_2 = first_vector * 3.2;
    
    std::cout << "Sum: (" << sum_vector.x  << "," << sum_vector.y << ")\n";
    std::cout << "Difference: (" << subtract_vector.x  << "," << subtract_vector.y << ")\n";
    std::cout << "Scaled: (" << scaled_vector.x  << "," << scaled_vector.y << ")\n";
    std::cout << "Scaled: (" << scaled_vector_2.x  << "," << scaled_vector_2.y << ")\n";
    std::cout << dot_product(first_vector,second_vector) << "\n";
    std::cout << length(second_vector) << "\n";
    std::cout << distance(first_vector,second_vector) << "\n";

    show_simulation(2,0.1);
    show_simulation(2,0.01);
    show_simulation(2,0.001);
    return 0;
}