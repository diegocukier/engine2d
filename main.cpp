#include <iostream>

int main() {

    double gravity = 9.81;
    double time = 2;
    double distance =  1.0/2 * gravity * time * time;
    std::cout << "Distance: " << distance << "m\n";

    return 0;
}