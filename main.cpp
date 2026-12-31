#include <iostream>
#include <cmath>

struct Vec2 
{
    double x = 0;
    double y = 0;
};


Vec2 operator+(Vec2 first_vector, Vec2 second_vector){
    Vec2 sum_vector;
    sum_vector.x = first_vector.x + second_vector.x;
    sum_vector.y = first_vector.y + second_vector.y;
    return sum_vector;
}

Vec2 operator-(Vec2 first_vector, Vec2 second_vector){
    Vec2 subtract_vector;
    subtract_vector.x = first_vector.x - second_vector.x;
    subtract_vector.y = first_vector.y - second_vector.y;
    return subtract_vector;
}
Vec2 operator*(double factor, Vec2 vector){
    Vec2 scaled_vector;
    scaled_vector.x = factor * vector.x;
    scaled_vector.y = factor * vector.y;
    return scaled_vector;
}
Vec2 operator*(Vec2 vector, double factor){
    Vec2 scaled_vector = factor * vector;
    return scaled_vector;
}

double dot_product(Vec2 first_vector, Vec2 second_vector){
    double result = first_vector.x * second_vector.x + first_vector.y * second_vector.y;
    return result;
}

double length(Vec2 first_vector){
    double result = std::sqrt(dot_product(first_vector,first_vector));
    return result;
}

double distance(Vec2 first_vector, Vec2 second_vector){
    Vec2 difference = first_vector - second_vector;
    double result = length(difference);
    return result;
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