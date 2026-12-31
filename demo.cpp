#include "raylib.h"
#include "Vec2.h"
#include <vector>
#include <cmath>
#include <algorithm>

// Constants and settings
const double pi = 3.14159265358979;
const double density = 1;
const Vec2 gravity = {0, -500};
int fps = 60;
double dt = 1.0 / fps;
int window_width = 800;
int window_height = 600;
double ground = 0;
double restitution = 0.8;
double friction = 0.5;

// Structs
struct Circle
{
    Vec2 position = {};
    Vec2 velocity = {};
    double radius = 0;
};

struct Box
{
    Vec2 position = {};
    Vec2 velocity = {};
    double width = 0;
    double height = 0;
    double angle = 0;
    double angular_velocity = 0;
};

// Physical properties
double mass(Circle circle)
{
    return density * pi * circle.radius * circle.radius;
}

double mass(Box box)
{
    return density * box.width * box.height;
}

double inverse_mass(Circle circle)
{
    return 1 / mass(circle);
}

double inverse_mass(Box box)
{
    return 1 / mass(box);
}

double moment_of_inertia(Box box)
{
    return mass(box) * (box.width * box.width + box.height * box.height) / 12;
}

// Circles
bool is_touching(Circle circle_1, Circle circle_2)
{
    double radius_sum = circle_1.radius + circle_2.radius;
    double distance_circles = distance(circle_1.position, circle_2.position);
    return distance_circles <= radius_sum;
}

Vec2 normal_vector(Circle circle_1, Circle circle_2)
{
    double magnitude = distance(circle_1.position, circle_2.position);
    if (magnitude == 0)
    {
        Vec2 normal = {0, 0};
        return normal;
    }
    else
    {
        Vec2 normal = {(circle_2.position.x - circle_1.position.x) / magnitude, (circle_2.position.y - circle_1.position.y) / magnitude};
        return normal;
    }
}

double separating_velocity(Circle circle_1, Circle circle_2)
{
    Vec2 relative_velocity = circle_2.velocity - circle_1.velocity;
    return dot_product(relative_velocity, normal_vector(circle_1, circle_2));
}

double impulse(Circle circle_1, Circle circle_2, double restitution)
{
    double velocity_change = -(1 + restitution) * separating_velocity(circle_1, circle_2);
    double inverse_mass_sum = inverse_mass(circle_1) + inverse_mass(circle_2);
    double j = velocity_change / inverse_mass_sum;
    return j;
}

double penetration_depth(Circle circle_1, Circle circle_2)
{
    return circle_1.radius + circle_2.radius - distance(circle_1.position, circle_2.position);
}

void collide_circles(Circle &circle_1, Circle &circle_2, double restitution)
{
    double depth = penetration_depth(circle_1, circle_2);
    Vec2 normal = normal_vector(circle_1, circle_2);
    double inverse_mass_1 = inverse_mass(circle_1);
    double inverse_mass_2 = inverse_mass(circle_2);
    double inverse_mass_sum = inverse_mass_1 + inverse_mass_2;
    circle_1.position = circle_1.position - ((depth * inverse_mass_1) / inverse_mass_sum) * normal;
    circle_2.position = circle_2.position + ((depth * inverse_mass_2) / inverse_mass_sum) * normal;

    if (separating_velocity(circle_1, circle_2) >= 0)
    {
        return;
    }

    double j = impulse(circle_1, circle_2, restitution);
    circle_1.velocity = circle_1.velocity - (j * inverse_mass_1) * normal;
    circle_2.velocity = circle_2.velocity + (j * inverse_mass_2) * normal;
}

void collide_with_floor(Circle &circle, double ground, double restitution)
{
    if (circle.position.y <= ground + circle.radius)
    {
        if (circle.velocity.y < 0)
        {
            circle.velocity.y = -restitution * circle.velocity.y;
        }
        circle.position.y = ground + circle.radius;
    }
}

void collide_with_walls(Circle &circle, double r_wall, double l_wall, double restitution)
{
    if (circle.position.x >= r_wall - circle.radius)
    {
        if (circle.velocity.x > 0)
        {
            circle.velocity.x = -restitution * circle.velocity.x;
        }
        circle.position.x = r_wall - circle.radius;
    }
    if (circle.position.x <= l_wall + circle.radius)
    {
        if (circle.velocity.x < 0)
        {
            circle.velocity.x = -restitution * circle.velocity.x;
        }
        circle.position.x = l_wall + circle.radius;
    }
}

// Boxes
void box_movement(Box &box)
{
    box.velocity = box.velocity + gravity * dt;
    box.position = box.position + box.velocity * dt;
    box.angle = box.angle + box.angular_velocity * dt;
}

std::vector<Vec2> find_vertex(Box box)
{
    Vec2 right = {std::cos(box.angle), std::sin(box.angle)};
    Vec2 up = {-std::sin(box.angle), std::cos(box.angle)};
    double half_width = box.width / 2;
    double half_height = box.height / 2;
    std::vector<Vec2> vertex_list = {};
    vertex_list.push_back(box.position + half_width * right + half_height * up);
    vertex_list.push_back(box.position + half_width * right - half_height * up);
    vertex_list.push_back(box.position - half_width * right - half_height * up);
    vertex_list.push_back(box.position - half_width * right + half_height * up);
    return vertex_list;
}

Vec2 point_velocity(Box box, Vec2 point)
{
    Vec2 r = point - box.position;
    Vec2 rotation_velocity = {-box.angular_velocity * r.y, box.angular_velocity * r.x};
    return box.velocity + rotation_velocity;
}

double impulse(Box box, Vec2 point, Vec2 normal, double restitution)
{
    double lever_arm = cross_product(point - box.position, normal);
    double j = -(1 + restitution) * dot_product(point_velocity(box, point), normal) /
               (inverse_mass(box) + lever_arm * lever_arm / moment_of_inertia(box));
    return j;
}

double friction_impulse(Box box, Vec2 point, Vec2 tangent, double j)
{
    double friction_j = impulse(box,point,tangent,0);
    double max_friction_j = friction * j;
    friction_j = std::clamp(friction_j, -max_friction_j, +max_friction_j);
    return friction_j;
}

void apply_impulse(Box &box, Vec2 point, Vec2 direction, double j)
{
            box.velocity = box.velocity + j / mass(box) * direction;
            box.angular_velocity = box.angular_velocity + cross_product(point - box.position, direction) * j / moment_of_inertia(box);
}

void collide_with_floor(Box &box)
{
    Vec2 normal = {0, 1};
    Vec2 floor_tangent = {1,0};
    double lowest_y = window_height;
    Vec2 lowest_point = {};
    for (Vec2 vertex : find_vertex(box))
    {
        if (vertex.y <= lowest_y)
        {
            lowest_y = vertex.y;
            lowest_point = vertex;
        }
    }
    if (lowest_y < ground)
    {
        if (dot_product(point_velocity(box, lowest_point), normal) < 0)
        {
            double j = impulse(box, lowest_point, normal, restitution);
            apply_impulse(box, lowest_point, normal, j);
            double friction_j = friction_impulse(box, lowest_point, floor_tangent, j);
            apply_impulse(box,lowest_point,floor_tangent,friction_j);
        }
        box.position.y = box.position.y + ground - lowest_y;
    }
}

void draw_box(Box box)
{
    Rectangle rectangle = {float(box.position.x), window_height - float(box.position.y), float(box.width), float(box.height)};
    Vector2 correction = {rectangle.width / 2, rectangle.height / 2};
    float angle_raylib = -box.angle * 180 / pi;
    DrawRectanglePro(rectangle, correction, angle_raylib, RED);
}

// Main program
int main()
{
    std::vector<Circle> circles = {};
    Box box_1 = {{0, 600}, {150,0}, 80, 40, 0, 2};
    double r_wall = 800;
    double l_wall = 0;
    int circle_count = 0;
    int iterations = 10;

    InitWindow(window_width, window_height, "Engine 2D");
    SetTargetFPS(fps);

    for (int i = 0; i < circle_count; i++)
    {
        double position_x = GetRandomValue(20, 750);
        double position_y = GetRandomValue(300, 580);
        Vec2 position = {position_x, position_y};
        double velocity_x = GetRandomValue(-100, 100);
        double velocity_y = 0;
        Vec2 velocity = {velocity_x, velocity_y};
        double radius = GetRandomValue(10, 20);
        Circle circle = {position, velocity, radius};
        circles.push_back(circle);
    }

    while (WindowShouldClose() == false)
    {
        box_movement(box_1);
        collide_with_floor(box_1);
        for (Circle &circle : circles)
        {
            circle.velocity = circle.velocity + gravity * dt;
            circle.position = circle.position + circle.velocity * dt;
        }
        int collision_counter = 0;
        for (int iteration = 0; iteration < iterations; iteration++)
        {
            collision_counter = 0;
            for (int element_1 = 0; element_1 < circles.size(); element_1++)
            {
                for (int element_2 = element_1 + 1; element_2 < circles.size(); element_2++)
                {
                    if (is_touching(circles[element_1], circles[element_2]))
                    {
                        collide_circles(circles[element_1], circles[element_2], restitution);
                        collision_counter++;
                    }
                }
            }
            for (Circle &circle : circles)
            {
                collide_with_floor(circle, ground, restitution);
                collide_with_walls(circle, r_wall, l_wall, restitution);
            }
        }
        BeginDrawing();
        ClearBackground(RAYWHITE);
        for (Circle circle : circles)
        {
            DrawCircle(circle.position.x, window_height - circle.position.y, circle.radius, BLUE);
        }
        draw_box(box_1);
        DrawText(TextFormat("Contacts: %d", collision_counter), 10, 10, 20, BLACK);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
