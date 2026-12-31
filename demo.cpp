#include "raylib.h"
#include "Vec2.h"
#include <vector>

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
    
    std::vector<Circle> circles = 
    {
    {{400,300},{-300,0},30},
    {{300,300},{100,100},50},
    {{0,600},{-90,-90},20},
    };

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
        for (Circle&circle : circles){
            circle.velocity = circle.velocity + gravity * dt;
            circle.position = circle.position + circle.velocity * dt;
            collide_with_floor(circle, floor, restitution);
            collide_with_walls(circle,r_wall,l_wall,restitution);
        }
        BeginDrawing();
        ClearBackground(RAYWHITE);
        for (Circle circle : circles){
                DrawCircle(circle.position.x, window_height - circle.position.y, circle.radius, BLUE);
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
