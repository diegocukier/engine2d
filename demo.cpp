#include "raylib.h"
#include "physics.h"

// WINDOW AND TIME PARAMETERS
int fps = 60;
// Physics updates per frame (known as substeps in physics engines)
int subticks = 8;
double dt = 1.0 / (fps * subticks);
int window_width = 800;
int window_height = 600;

// SCENE BOUNDARIES
double floor_y = 0;
double right_wall_x = 800;
double left_wall_x = 0;

// COLORS
std::vector<Color> shape_colors = {RED, SKYBLUE, GOLD, PURPLE, LIME, ORANGE};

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
        Circle circle = {position, radius, velocity};
        circles.push_back(circle);
    }
    return circles;
}

std::vector<Box> box_pile(int count, double gap)
{
    std::vector<Box> box_list = {};
    double box_width = 80;
    double box_height = 40;
    double position_x = window_width / 2.0;
    double position_y = floor_y + gap + box_height / 2;
    for (int i = 0; i < count; i++)
    {
        Box box = {{position_x, position_y}, box_width, box_height};
        box_list.push_back(box);
        position_y = position_y + box_height + gap;
    }
    return box_list;
}

// DRAWING FUNCTIONS

void draw_box(Box box, Color color)
{
    float outline_thickness = 2;
    // The screen's y axis points down
    float angle_raylib = -box.angle * 180 / pi;
    Rectangle outline = {float(box.position.x), window_height - float(box.position.y), float(box.width), float(box.height)};
    Vector2 outline_correction = {outline.width / 2, outline.height / 2};
    DrawRectanglePro(outline, outline_correction, angle_raylib, BLACK);
    Rectangle rectangle = {float(box.position.x), window_height - float(box.position.y), float(box.width) - 2 * outline_thickness, float(box.height) - 2 * outline_thickness};
    Vector2 correction = {rectangle.width / 2, rectangle.height / 2};
    DrawRectanglePro(rectangle, correction, angle_raylib, color);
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
    std::vector<Box> boxes = box_pile(5, 60);
    Surface floor_surface = {{0, floor_y}, {0, 1}};
    Surface left_wall = {{left_wall_x, 0}, {1, 0}};
    Surface right_wall = {{right_wall_x, 0}, {-1, 0}};
    surfaces.push_back(floor_surface);
    surfaces.push_back(left_wall);
    surfaces.push_back(right_wall);
    int frame_iterations = 10;

    while (WindowShouldClose() == false)
    {
        if (IsKeyPressed(KEY_SPACE))
        {
            Box thrown_box = {{50, 100}, 80, 40, {800, 100}};
            boxes.push_back(thrown_box);
        }
        for (int subtick = 0; subtick < subticks; subtick++)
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
        }

        // Drawing
        BeginDrawing();
        ClearBackground(RAYWHITE);
        int color_index = 0;
        for (Circle circle : circles)
        {
            DrawCircle(circle.position.x, window_height - circle.position.y, circle.radius, shape_colors[color_index % shape_colors.size()]);
            color_index++;
        }
        color_index = 0;
        for (Box box : boxes)
        {
            draw_box(box, shape_colors[color_index % shape_colors.size()]);
            color_index++;
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
