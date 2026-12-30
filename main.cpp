#include <iostream>

int main() {

    double gravity = -9.81;
    double dt = 0.0001;
    double position = 0;
    double velocity = 0;
    double total_time = 2;
    for (int count = 0; count < total_time/dt; count ++) {
        velocity += gravity * dt;
        position += velocity * dt;        
    }

    std::cout << "Velocity: " << velocity << "m/s\n";
    std::cout << "Position: " << position << "m\n";

    return 0;
}