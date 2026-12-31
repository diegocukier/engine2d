#include "raylib.h"
#include "Vec2.h"


int main()
{
    Vec2 position = {400,300};
    Vec2 velocity = {100,0};
    Vec2 gravity = {0,-500};
    int fps = 60;
    double dt = 1.0/fps;
    double radius = 30;

    int window_width = 800;
    int window_height = 600;
    InitWindow(window_width,window_height, "Engine 2D");
    SetTargetFPS(fps);
    
    while (WindowShouldClose() == false){
        velocity = velocity + gravity * dt;
        position = position + velocity * dt;
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawCircle(position.x,window_height - position.y,radius,BLUE);      
        EndDrawing();

    }

    CloseWindow();
    return 0;
}
