#include <iostream>
#include <cmath>


#pragma once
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

Vec2 operator/(Vec2 vector, double divisor){
    Vec2 result = vector * (1/divisor);
    return result;
}

double dot_product(Vec2 first_vector, Vec2 second_vector){
    double result = first_vector.x * second_vector.x + first_vector.y * second_vector.y;
    return result;
}

double cross_product(Vec2 first_vector, Vec2 second_vector){
    double result = first_vector.x * second_vector.y - (first_vector.y * second_vector.x);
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