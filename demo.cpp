#include "raylib.h"
#include "Vec2.h"

void collide_with_floor(Vec2 &position, Vec2 &velocity, double radius, double floor, double restitution)
{
    if (position.y <= floor + radius)
    {
        velocity.y = -restitution * velocity.y;
        position.y = floor + radius;
    }
}

void collide_with_walls(Vec2 &position, Vec2 &velocity, double radius, double r_wall, double l_wall, double restitution)
{
        if (position.x >= r_wall - radius)
        {
            velocity.x = -restitution * velocity.x;
            position.x = r_wall - radius;
        }
        if (position.x <= l_wall + radius)
        {
            velocity.x = -restitution * velocity.x;
            position.x = l_wall + radius;
        }
}

int main()
{
    Vec2 position = {400, 300};
    Vec2 velocity = {-300, 0};
    Vec2 gravity = {0, -500};
    int fps = 60;
    double dt = 1.0 / fps;
    double radius = 30;
    int window_width = 800;
    int window_height = 600;
    double floor = 0;
    double restitution = 0.8;
    double r_wall = 800;
    double l_wall = 0;

    InitWindow(window_width, window_height, "Engine 2D");
    SetTargetFPS(fps);
    while (WindowShouldClose() == false)
    {
        velocity = velocity + gravity * dt;
        position = position + velocity * dt;
        collide_with_floor(position, velocity, radius, floor, restitution);
        collide_with_walls(position,velocity,radius,r_wall,l_wall,restitution);
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawCircle(position.x, window_height - position.y, radius, BLUE);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
