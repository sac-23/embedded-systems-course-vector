// Testcase 1: Geometry and Sensor Data Processing
#include "math_utils.h"

#define RADIUS 5
#define SCALE_VAL(v, factor) (((v) + 10) * (factor))

/* Entry point for sensor calculation */
int main() {
    double radius = 4.5;
    double area = circle_area(RADIUS); // Expands RADIUS to 5

    int raw = 25;
    int adjusted = SCALE_VAL(raw, 3);
    int peak = MAX_OF(adjusted, 100);

    // Partial identifier check (must not replace PI inside PI_COUNT)
    int PI_COUNT = 2;
    int divisor_check = peak / PI_COUNT;

    return (int)area + divisor_check;
}

