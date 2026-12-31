#include "raylib.h"
#include "Vec2.h"
#include <vector>
const double pi = 3.14159265358979;

struct Circle
{
    Vec2 position = {};
    Vec2 velocity = {};
    double radius = 0;
};

void collide_with_floor(Circle &circle, double floor, double restitution)
{
    if (circle.position.y <= floor + circle.radius)
    {
        circle.velocity.y = -restitution * circle.velocity.y;
        circle.position.y = floor + circle.radius;
    }
}

void collide_with_walls(Circle &circle, double r_wall, double l_wall, double restitution)
{
    if (circle.position.x >= r_wall - circle.radius)
    {
        circle.velocity.x = -restitution * circle.velocity.x;
        circle.position.x = r_wall - circle.radius;
    }
    if (circle.position.x <= l_wall + circle.radius)
    {
        circle.velocity.x = -restitution * circle.velocity.x;
        circle.position.x = l_wall + circle.radius;
    }
}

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

double mass(Circle circle)
{
    double density = 1;
    return density * pi * circle.radius * circle.radius;
}

double impulse(Circle circle_1, Circle circle_2, double restitution)
{
    double velocity_change = -(1 + restitution) * separating_velocity(circle_1, circle_2);
    double inverse_mass_sum = 1 / mass(circle_1) + 1 / mass(circle_2);
    double j = velocity_change / inverse_mass_sum;
    return j;
}

void collide_circles(Circle &circle_1, Circle &circle_2, double restitution)
{

    if (separating_velocity(circle_1, circle_2) >= 0)
    {
        return;
    }
    else
    {
        double j = impulse(circle_1, circle_2, restitution);
        Vec2 normal = normal_vector(circle_1, circle_2);
        circle_1.velocity = circle_1.velocity - (j / mass(circle_1)) * normal;
        circle_2.velocity = circle_2.velocity + (j / mass(circle_2)) * normal;
    }
}

int main()
{

    std::vector<Circle> circles = {};
    Vec2 gravity = {0, -500};
    int fps = 60;
    double dt = 1.0 / fps;
    int window_width = 800;
    int window_height = 600;
    double floor = 0;
    double restitution = 0.8;
    double r_wall = 800;
    double l_wall = 0;
    int circle_count = 3;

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
        for (Circle &circle : circles)
        {
            circle.velocity = circle.velocity + gravity * dt;
            circle.position = circle.position + circle.velocity * dt;
            collide_with_floor(circle, floor, restitution);
            collide_with_walls(circle, r_wall, l_wall, restitution);
        }
        int collision_counter = 0;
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
        BeginDrawing();
        ClearBackground(RAYWHITE);
        for (Circle circle : circles)
        {
            DrawCircle(circle.position.x, window_height - circle.position.y, circle.radius, BLUE);
        }
        DrawText(TextFormat("Contacts: %d", collision_counter), 10, 10, 20, BLACK);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
