#include <iostream>
#include <cmath>
#include "Vec2.h"
#include <string>
#include "physics.h"

// SETTINGS
const double tolerance = 0.00001;

// VALUES: compare a result with the expected value

void check(std::string test_name, double actual_value, double expected_value, double tol = tolerance)
{
    if (std::abs(expected_value - actual_value) < tol)
    {
        std::cout << "PASS: " << test_name << "\n";
    }
    else
    {
        std::cout << "FAIL: " << test_name << " " << actual_value << " | expected value: " << expected_value << "\n";
    }
}

void check(std::string test_name, Vec2 actual_value, Vec2 expected_value)
{
    if (distance(expected_value, actual_value) < tolerance)
    {
        std::cout << "PASS: " << test_name << "\n";
    }
    else
    {
        std::cout << "FAIL: " << test_name << " (" << actual_value.x << ", " << actual_value.y << ")"
                  << " | expected value: (" << expected_value.x << ", " << expected_value.y << ")\n";
    }
}

// COLLISIONS: collide copies of two shapes and check a law of physics

void check_momentum(std::string test_name, Box box_1, Box box_2)
{
    Vec2 initial_momentum = momentum(box_1) + momentum(box_2);
    collide_shapes(box_1, box_2);
    Vec2 final_momentum = momentum(box_1) + momentum(box_2);
    check(test_name, final_momentum, initial_momentum);
}

void check_momentum(std::string test_name, Circle circle_1, Circle circle_2)
{
    Vec2 initial_momentum = momentum(circle_1) + momentum(circle_2);
    collide_shapes(circle_1, circle_2);
    Vec2 final_momentum = momentum(circle_1) + momentum(circle_2);
    check(test_name, final_momentum, initial_momentum);
}

void check_bounce(std::string test_name, Box box_1, Box box_2)
{
    std::vector<Vec2> contact_points = find_contact_points(box_1, box_2);
    Vec2 normal = find_contact(box_1, box_2).normal;
    double original_friction = friction;
    Box initial_box_1 = box_1;
    Box initial_box_2 = box_2;
    double checked_expected_velocity = 0;
    double checked_final_velocity = 0;
    double min_excess_velocity = INFINITY;
    friction = 0;
    collide_shapes(box_1, box_2);
    friction = original_friction;

    // The expected velocity is a minimum: pushing one point can speed up another, so check the smallest excess
    for (Vec2 contact_point : contact_points)
    {
        double expected_velocity = -restitution * separating_velocity(initial_box_1, initial_box_2, contact_point, normal);
        double final_relative_velocity = separating_velocity(box_1, box_2, contact_point, normal);
        double excess_velocity = final_relative_velocity - expected_velocity;
        if (excess_velocity < min_excess_velocity)
        {
            checked_expected_velocity = expected_velocity;
            checked_final_velocity = final_relative_velocity;
            min_excess_velocity = excess_velocity;
        }
    }

    // The contact passes only approximate the result, so allow 1%
    check(test_name, checked_final_velocity, checked_expected_velocity, 0.01 * checked_expected_velocity);
}

void check_bounce(std::string test_name, Circle circle_1, Circle circle_2)
{
    Vec2 normal = find_contact(circle_1, circle_2).normal;
    double initial_relative_velocity = separating_velocity(circle_1, circle_2, normal);
    collide_shapes(circle_1, circle_2);
    double final_relative_velocity = separating_velocity(circle_1, circle_2, normal);
    check(test_name, final_relative_velocity, -restitution * initial_relative_velocity);
}

void check_angular_momentum(std::string test_name, Box box_1, Box box_2)
{
    Vec2 contact_point = find_contact_points(box_1, box_2)[0];
    double initial_angular_momentum = angular_momentum(box_1, contact_point) + angular_momentum(box_2, contact_point);
    collide_shapes(box_1, box_2);
    double final_angular_momentum = angular_momentum(box_1, contact_point) + angular_momentum(box_2, contact_point);
    check(test_name, final_angular_momentum, initial_angular_momentum);
}

// MAIN

int main()
{
    // Vectors
    Vec2 vector_1{3, 4};
    Vec2 vector_2{1, 2};
    Vec2 vector_3 = {6, 4};
    double factor = 3;
    double divisor = 2;
    double vector_1_length = length(vector_1);
    Vec2 vector_summed = vector_1 + vector_2;
    double vector_distance = distance(vector_1, vector_2);
    Vec2 vector_subtracted = vector_1 - vector_2;
    Vec2 vector_1_scaled = factor * vector_1;
    Vec2 vector_1_scaled_reversed = vector_1 * factor;
    Vec2 vector_divided = vector_3 / divisor;
    double dot_product_1_2 = dot_product(vector_1, vector_2);
    double cross_product_1_2 = cross_product(vector_1, vector_2);

    // Head-on collision, without rotation
    Box head_on_1 = {{100, 100}, 40, 40, {50, 0}, 0, 0};
    Box head_on_2 = {{140, 100}, 40, 40, {-30, 0}, 0, 0};

    // Collision between rotating boxes
    Box rotating_1 = {{100, 100}, 40, 40, {60, 10}, 0, 1};
    Box rotating_2 = {{150, 120}, 60, 30, {-40, 0}, 0, -2};

    // Oblique collision between circles
    Circle circle_1 = {{100, 100}, 20, {50, 0},};
    Circle circle_2 = {{125, 110}, 10, {-30, 0},};

    // Vector checks
    check("length", vector_1_length, 5);
    check("sum", vector_summed, {4, 6});
    check("distance", vector_distance, 2.82843);
    check("subtraction", vector_subtracted, {2, 2});
    check("scale", vector_1_scaled, {9, 12});
    check("scale_reversed", vector_1_scaled_reversed, {9, 12});
    check("vector divided", vector_divided, {3, 2});
    check("dot product", dot_product_1_2, 11);
    check("cross product", cross_product_1_2, 2);

    // Collision checks
    check_momentum("head-on box collision momentum", head_on_1, head_on_2);
    check_momentum("rotating box collision momentum", rotating_1, rotating_2);
    check_bounce("head-on box collision bounce", head_on_1, head_on_2);
    check_bounce("rotating box collision bounce", rotating_1, rotating_2);
    check_angular_momentum("head-on box collision angular momentum", head_on_1, head_on_2);
    check_angular_momentum("rotating box collision angular momentum", rotating_1, rotating_2);
    check_momentum("circle collision momentum", circle_1, circle_2);
    check_bounce("circle collision bounce", circle_1, circle_2);
}
