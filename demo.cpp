#include "raylib.h"
#include "physics.h"

// WINDOW AND TIME PARAMETERS
int fps = 60;
double dt = 1.0 / fps;
int window_width = 800;
int window_height = 600;

// SCENE BOUNDARIES
double floor_y = 0;
double right_wall_x = 800;
double left_wall_x = 0;

// SCENE FUNCTIONS
std::vector<Circle> random_circles(int count)
{
    std::vector<Circle> circles = {};
    for (int i = 0; i < count; i++)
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
    return circles;
}

// DRAWING FUNCTIONS

void draw_box(Box box)
{
    // The screen's y axis points down
    Rectangle rectangle = {float(box.position.x), window_height - float(box.position.y), float(box.width), float(box.height)};
    Vector2 correction = {rectangle.width / 2, rectangle.height / 2};
    float angle_raylib = -box.angle * 180 / pi;
    DrawRectanglePro(rectangle, correction, angle_raylib, RED);
}

// MAIN

int main()
{
    // Window
    InitWindow(window_width, window_height, "Engine 2D");
    SetTargetFPS(fps);

    // Scene setup
    std::vector<Circle> circles = random_circles(0);
    std::vector<Surface> surfaces = {};
    Surface floor_surface = {{0, floor_y}, {0, 1}};
    Surface left_wall = {{left_wall_x, 0}, {1, 0}};
    Surface right_wall = {{right_wall_x, 0}, {-1, 0}};
    surfaces.push_back(floor_surface);
    surfaces.push_back(left_wall);
    surfaces.push_back(right_wall);
    std::vector<Box> boxes = {};
    Box box_1 = {{250, 200}, {100, 0}, 80, 40, 0, 0};
    Box box_2 = {{550, 300}, {0, 0}, 80, 40, 0.5, 0};
    boxes.push_back(box_1);
    boxes.push_back(box_2);
    int frame_iterations = 10;

    while (WindowShouldClose() == false)
    {
        // Simulation step: move everything, then correct the contacts several times
        for (Box &box : boxes)
        {
            move_shape(box, dt);
        }
        for (Circle &circle : circles)
        {
            move_shape(circle, dt);
        }
        for (int iteration = 0; iteration < frame_iterations; iteration++)
        {
            for (int index_1 = 0; index_1 < circles.size(); index_1++)
            {
                for (int index_2 = index_1 + 1; index_2 < circles.size(); index_2++)
                {
                    collide_shapes(circles[index_1], circles[index_2]);
                }
            }
            for (int index_1 = 0; index_1 < boxes.size(); index_1++)
            {
                for (int index_2 = index_1 + 1; index_2 < boxes.size(); index_2++)
                {
                    collide_shapes(boxes[index_1], boxes[index_2]);
                }
            }
            for (Circle &circle : circles)
            {
                for (Surface surface : surfaces)
                {
                    collide_with_surface(circle, surface);
                }
            }
            for (Box &box : boxes)
            {
                for (Surface surface : surfaces)
                {
                    collide_with_surface(box, surface);
                }
            }
        }

        // Drawing
        BeginDrawing();
        ClearBackground(RAYWHITE);
        for (Circle circle : circles)
        {
            DrawCircle(circle.position.x, window_height - circle.position.y, circle.radius, BLUE);
        }
        for (Box box : boxes)
        {
            draw_box(box);
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
