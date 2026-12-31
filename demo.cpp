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
double r_wall = 800;
double l_wall = 0;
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

struct Surface
{
    Vec2 point = {};
    Vec2 normal = {};
};

struct Interval
{
    double start = 0;
    double end = 0;
};

struct Axes
{
    Vec2 right = {};
    Vec2 up = {};
};

struct Contact
{
    bool touching = false;
    double depth = 0;
    Vec2 normal = {};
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

double rotation_effect(Box box, Vec2 point, Vec2 normal)
{
    Vec2 lever_arm = point - box.position;
    double rotational_factor = cross_product(lever_arm, normal) * cross_product(lever_arm, normal) / moment_of_inertia(box);
    return rotational_factor;
}

// Circles
void move_shape(Circle &circle)
{
    circle.velocity = circle.velocity + gravity * dt;
    circle.position = circle.position + circle.velocity * dt;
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

double separating_velocity(Circle circle_1, Circle circle_2, Vec2 normal)
{
    Vec2 relative_velocity = circle_2.velocity - circle_1.velocity;
    return dot_product(relative_velocity, normal);
}

double impulse(Circle circle_1, Circle circle_2, Vec2 normal, double bounce)
{
    double velocity_change = -(1 + bounce) * separating_velocity(circle_1, circle_2, normal);
    double inverse_mass_sum = inverse_mass(circle_1) + inverse_mass(circle_2);
    double j = velocity_change / inverse_mass_sum;
    return j;
}

double impulse(Circle circle, Vec2 normal, double bounce)
{
    double j = -(1 + bounce) * dot_product(circle.velocity, normal) * mass(circle);
    return j;
}

void apply_impulse(Circle &circle, Vec2 direction, double j)
{
    circle.velocity = circle.velocity + (j / mass(circle)) * direction;
}

double penetration_depth(Circle circle_1, Circle circle_2)
{
    return circle_1.radius + circle_2.radius - distance(circle_1.position, circle_2.position);
}

void collide_circles(Circle &circle_1, Circle &circle_2)
{
    double depth = penetration_depth(circle_1, circle_2);
    Vec2 normal = normal_vector(circle_1, circle_2);
    double inverse_mass_1 = inverse_mass(circle_1);
    double inverse_mass_2 = inverse_mass(circle_2);
    double inverse_mass_sum = inverse_mass_1 + inverse_mass_2;
    circle_1.position = circle_1.position - ((depth * inverse_mass_1) / inverse_mass_sum) * normal;
    circle_2.position = circle_2.position + ((depth * inverse_mass_2) / inverse_mass_sum) * normal;

    if (separating_velocity(circle_1, circle_2, normal) >= 0)
    {
        return;
    }

    double j = impulse(circle_1, circle_2, normal, restitution);
    apply_impulse(circle_1, normal, -j);
    apply_impulse(circle_2, normal, j);
}

void collide_with_surface(Circle &circle, Surface surface)
{
    Vec2 deepest_point = circle.position - circle.radius * surface.normal;
    double depth = dot_product((surface.point - deepest_point), surface.normal);
    if (depth > 0)
    {
        double normal_velocity = dot_product(circle.velocity, surface.normal);
        if (normal_velocity < 0)
        {
            double j = impulse(circle, surface.normal, restitution);
            apply_impulse(circle, surface.normal, j);
        }
        circle.position = circle.position + depth * surface.normal;
    }
}

// Boxes
void move_shape(Box &box)
{
    box.velocity = box.velocity + gravity * dt;
    box.position = box.position + box.velocity * dt;
    box.angle = box.angle + box.angular_velocity * dt;
}

Axes find_axes(Box box)
{
    Vec2 right = {std::cos(box.angle), std::sin(box.angle)};
    Vec2 up = {-std::sin(box.angle), std::cos(box.angle)};
    return {right, up};
}

std::vector<Vec2> find_vertex(Box box)
{
    Axes axes = find_axes(box);
    double half_width = box.width / 2;
    double half_height = box.height / 2;
    std::vector<Vec2> vertex_list = {};
    vertex_list.push_back(box.position + half_width * axes.right + half_height * axes.up);
    vertex_list.push_back(box.position + half_width * axes.right - half_height * axes.up);
    vertex_list.push_back(box.position - half_width * axes.right - half_height * axes.up);
    vertex_list.push_back(box.position - half_width * axes.right + half_height * axes.up);
    return vertex_list;
}

bool is_inside(Box box, Vec2 point)
{
    Axes axes = find_axes(box);
    Vec2 center_to_point = point - box.position;
    double box_x = dot_product(axes.right,center_to_point);
    double box_y = dot_product(axes.up,center_to_point);
    if (std::abs(box_x) <= box.width/2 && std::abs(box_y) <= box.height/2)
    {
        return true;
    }
    return false;
}

Vec2 find_contact_point(Box box_1, Box box_2)
{
    Vec2 contact_points_sum = {};
    int contact_points_number = 0;
    for (Vec2 vertex : find_vertex(box_1))
    {
        if (is_inside(box_2,vertex))
        {
            contact_points_sum = contact_points_sum + vertex;
            contact_points_number ++;
        }
    }
    for (Vec2 vertex : find_vertex(box_2))
    {
        if (is_inside(box_1,vertex))
        {
            contact_points_sum = contact_points_sum + vertex;
            contact_points_number ++;
        }
    }
    if (contact_points_number == 0)
    {
        return (box_1.position + box_2.position)/2;
    }
    return contact_points_sum / contact_points_number;
}

Interval shadow(Box box, Vec2 axis)
{
    std::vector<Vec2> vertex_list = find_vertex(box);
    double start = dot_product(vertex_list[0], axis);
    double end = start;
    for (Vec2 vertex : vertex_list)
    {
        double projection = dot_product(vertex, axis);
        if (projection < start)
        {
            start = projection;
        }
        if (projection > end)
        {
            end = projection;
        }
    }
    return {start, end};
}

double overlap(Interval interval_1, Interval interval_2)
{
    double max_start = std::max(interval_1.start, interval_2.start);
    double min_end = std::min(interval_1.end, interval_2.end);
    return min_end - max_start;
}

Contact find_contact(Box box_1, Box box_2)
{
    Axes axes_1 = find_axes(box_1);
    Axes axes_2 = find_axes(box_2);
    std::vector<Vec2> axes = {axes_1.right, axes_1.up, axes_2.right, axes_2.up};
    double min_depth = overlap(shadow(box_1, axes[0]), shadow(box_2, axes[0]));
    Vec2 contact_axis = axes[0];
    for (Vec2 axis : axes)
    {
        double depth = overlap(shadow(box_1, axis), shadow(box_2, axis));
        if (depth < 0)
        {
            return {};
        }
        if (depth < min_depth)
        {
            min_depth = depth;
            contact_axis = axis;
        }
    }
    if (dot_product(contact_axis, box_2.position - box_1.position) < 0)
    {
        contact_axis = -1 * contact_axis;
    }
    return {true, min_depth, contact_axis};
}

Vec2 point_velocity(Box box, Vec2 point)
{
    Vec2 r = point - box.position;
    Vec2 rotation_velocity = {-box.angular_velocity * r.y, box.angular_velocity * r.x};
    return box.velocity + rotation_velocity;
}

double separating_velocity(Box box_1, Box box_2, Vec2 contact_point, Vec2 normal)
{
    return dot_product(point_velocity(box_2,contact_point) - point_velocity(box_1,contact_point), normal);
}

double impulse(Box box, Vec2 point, Vec2 normal, double bounce)
{
    double lever_arm = cross_product(point - box.position, normal);
    double j = -(1 + bounce) * dot_product(point_velocity(box, point), normal) /
               (inverse_mass(box) + lever_arm * lever_arm / moment_of_inertia(box));
    return j;
}

double impulse(Box box_1, Box box_2, Vec2 contact_point, Vec2 normal, double bounce)
{
    double separating_velocity = dot_product(point_velocity(box_2,contact_point) - point_velocity(box_1,contact_point), normal);
    double total_mobility = inverse_mass(box_1) + rotation_effect(box_1, contact_point, normal) + 
    inverse_mass(box_2) + rotation_effect(box_2, contact_point, normal);
    double j = -(1 + bounce) * separating_velocity/total_mobility;
    return j;
}

Vec2 tangent_vector(Vec2 normal)
{
    return {normal.y, -normal.x};
}

double friction_impulse(Box box, Vec2 point, Vec2 tangent, double j)
{
    double friction_j = impulse(box, point, tangent, 0);
    double max_friction_j = friction * j;
    friction_j = std::clamp(friction_j, -max_friction_j, +max_friction_j);
    return friction_j;
}

void apply_impulse(Box &box, Vec2 point, Vec2 direction, double j)
{
    box.velocity = box.velocity + j / mass(box) * direction;
    box.angular_velocity = box.angular_velocity + cross_product(point - box.position, direction) * j / moment_of_inertia(box);
}

void collide_boxes(Box &box_1, Box &box_2)
{
    Contact contact = find_contact(box_1,box_2);

    if (contact.touching)
    {

        Vec2 contact_point = find_contact_point(box_1,box_2);
        double inverse_mass_1 = inverse_mass(box_1);
        double inverse_mass_2 = inverse_mass(box_2);
        double inverse_mass_sum = inverse_mass_1 + inverse_mass_2;
        box_1.position = box_1.position - ((contact.depth * inverse_mass_1) / inverse_mass_sum) * contact.normal;
        box_2.position = box_2.position + ((contact.depth * inverse_mass_2) / inverse_mass_sum) * contact.normal;
        if (separating_velocity(box_1,box_2,contact_point,contact.normal) >= 0)
        {
            return ;
        }
        double j = impulse(box_1,box_2,contact_point,contact.normal,restitution);
        apply_impulse(box_1, contact_point, contact.normal, -j);
        apply_impulse(box_2, contact_point, contact.normal, j);
    }
}

void collide_with_surface(Box &box, Surface surface)
{
    Vec2 tangent = tangent_vector(surface.normal);
    double max_depth = 0;
    Vec2 deepest_vertex = {};

    for (Vec2 vertex : find_vertex(box))
    {
        double depth = dot_product(surface.point - vertex, surface.normal);
        if (depth > max_depth)
        {
            max_depth = depth;
            deepest_vertex = vertex;
        }
    }
    if (max_depth > 0)
    {
        double normal_velocity = dot_product(point_velocity(box, deepest_vertex), surface.normal);
        if (normal_velocity < 0)
        {
            double j = impulse(box, deepest_vertex, surface.normal, restitution);
            apply_impulse(box, deepest_vertex, surface.normal, j);
            double friction_j = friction_impulse(box, deepest_vertex, tangent, j);
            apply_impulse(box, deepest_vertex, tangent, friction_j);
        }
        box.position = box.position + max_depth * surface.normal;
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
    std::vector<Surface> surfaces = {};
    Surface floor_surface = {{0, ground}, {0, 1}};
    surfaces.push_back(floor_surface);
    Surface left_wall = {{l_wall, 0}, {1, 0}};
    surfaces.push_back(left_wall);
    Surface right_wall = {{r_wall, 0}, {-1, 0}};
    surfaces.push_back(right_wall);
    std::vector<Box> boxes = {};
    Box box_1 = {{400, 100}, {0, 0}, 120, 60, 0, 0};
    boxes.push_back(box_1);
    Box box_2 = {{430, 300}, {0, 0}, 80, 40, 0, 0};
    boxes.push_back(box_2);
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
        for (Box &box : boxes)
        {
            move_shape(box);
        }
        for (Circle &circle : circles)
        {
            move_shape(circle);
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
                        collide_circles(circles[element_1], circles[element_2]);
                        collision_counter++;
                    }
                }
            }
            for (int element_1 = 0; element_1 < boxes.size(); element_1++)
            {
                for (int element_2 = element_1 + 1; element_2 < boxes.size(); element_2++)
                {
                    collide_boxes(boxes[element_1], boxes[element_2]);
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
        DrawText(TextFormat("Contacts: %d", collision_counter), 10, 10, 20, BLACK);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
