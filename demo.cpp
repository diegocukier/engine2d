#include "raylib.h"
#include "Vec2.h"


struct Circle {
    Vec2 position = {};
    Vec2 velocity = {};
    double radius = 0;
};

void collide_with_floor(Circle&circle, double floor, double restitution)
{
    if (circle.position.y <= floor + circle.radius)
    {
        circle.velocity.y = -restitution * circle.velocity.y;
        circle.position.y = floor + circle.radius;
    }
}

void collide_with_walls(Circle&circle, double r_wall, double l_wall, double restitution)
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

int main()
{

    Circle circle_1{{400,300},{-300,0},30};
    Vec2 gravity = {0, -500};
    int fps = 60;
    double dt = 1.0 / fps;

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
        circle_1.velocity = circle_1.velocity + gravity * dt;
        circle_1.position = circle_1.position + circle_1.velocity * dt;
        collide_with_floor(circle_1, floor, restitution);
        collide_with_walls(circle_1,r_wall,l_wall,restitution);
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawCircle(circle_1.position.x, window_height - circle_1.position.y, circle_1.radius, BLUE);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
