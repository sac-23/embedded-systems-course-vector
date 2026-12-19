// Mathematical utility header
#define PI 3.14159
#define SQUARE(x) ((x) * (x))
#define MAX_OF(a, b) ((a) > (b) ? (a) : (b))

/* Compute area of a circle */
double circle_area(double r) {
    return PI * SQUARE(r);
}

