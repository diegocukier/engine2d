#include <iostream>
#include <cmath>
#include "Vec2.h"
#include <string>

void check (std::string test_name, double actual_value, double expected_value){
    const double tolerance = 0.00001;
    if (std::abs(expected_value - actual_value) < tolerance)
    {
        std::cout << "PASS: " << test_name << "\n";
    }
    else
    {
        std::cout << "FAIL: " << test_name << " " << actual_value << "\n";
    }

}



int main()
{

    Vec2 vector_1{3, 4};
    Vec2 vector_2{1, 2};
    Vec2 vector_3 = {6,4};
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
    double cross_product_1_2 = cross_product(vector_1,vector_2);

    check("length", vector_1_length , 5);
    check("sum x", vector_summed.x , 4);
    check("sum y", vector_summed.y , 6);
    check("distance", vector_distance , 2.82843);
    check("subtraction x", vector_subtracted.x , 2);
    check("subtraction y", vector_subtracted.y , 2);
    check("scale x", vector_1_scaled.x , 9);
    check("scale y", vector_1_scaled.y , 12 );
    check("scale_reversed x", vector_1_scaled_reversed.x , 9);
    check("scale_reversed y", vector_1_scaled_reversed.y , 12);
    check("vector divided x", vector_divided.x, 3);
    check("vector divided y", vector_divided.y, 2);
    check("dot product", dot_product_1_2 , 11);
    check("cross product", cross_product_1_2, 2);
}
