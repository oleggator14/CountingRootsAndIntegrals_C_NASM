#include "area.h"
#include <math.h>

int root_iterations;

double root(func f, func g, func df, func dg, double a, double b, double eps1) {
    double Fa;           // func value at a
    double Fb;           // func value at b
    double F_mid;        // func value at mid
    double chord_mid;    // chord value at mid
    int is_increasing;   // F' > 0
    int is_convex;       // F'' > 0
    double next_a;       // next value of a
    double next_b;       // next value of b
    root_iterations = 0; // iterations counter

    // normalize the values of a and b (change them if a > b)
    if (a > b) {
        double temp = a;
        a = b;
        b = temp;
    }

    // calculate the value of F(x) = f(x) - g(x) at the endpoints
    Fa = f(a) - g(a);
    Fb = f(b) - g(b);

    // determine the sign of the first derivative (monotonicity)
    is_increasing = (Fa < Fb);

    // determine the sign of the second derivative (convexity)
    F_mid = f((a + b) / 2.0) - g((a + b) / 2.0);
    chord_mid = (Fa + Fb) / 2.0;

    // if the function's graph lies below the chord then it is strictly convex downwarn (F'' > 0)
    is_convex = (F_mid < chord_mid);

    // breakpoint - the interval lenght is strictly less than eps1
    while (b - a > eps1) {

        // calculate the value of F(x) = f(x) - g(x) at the endpoints
        Fa = f(a) - g(a);
        Fb = f(b) - g(b);

        // check if F'(x) and F''(x) have the same sign and apply the formulas based on it
        if (is_increasing == is_convex) {

            // secant method for the left boundary
            next_a = a - Fa * (b - a) / (Fb - Fa);

            // Newton's method (tangent) for the right boundary: c = b - F(b)/F'(b)
            next_b = b - (Fb / (df(b) - dg(b)));

        } else {

            // conversely
            next_a = a - (Fa / (df(a) - dg(a)));

            next_b = a - Fa * (b - a) / (Fb - Fa);
        }

        // update the boundaries of the interval
        a = next_a;
        b = next_b;
        ++root_iterations;
    }

    // return the midpoint of the narrowed interval
    return (a + b) / 2.0;
}

// The function calculates the integral using the rectangle method for a given number of steps n
static double calc_rectangles(func f, double a, double b, int n) {
    double d = (b - a) / n; // lenght of each of n intervals
    double sum = 0.0;       // sum of all rectangles heights
    double x;               // variable for rectangle midpoints

    // go through all n rectangles
    for (int i = 0; i < n; i++) {
        // find midpoint of current rectangle using formula: a + (i + 0.5) * d
        x = a + (i + 0.5) * d;

        // find current rectangle height and add to the sum
        sum += f(x);
    }

    // return total area
    return sum * d;
}

double integral(func f, double a, double b, double eps2) {
    int n = 20; // initial number of partitions

    // calculate integral for the first partition
    double I_n = calc_rectangles(f, a, b, n);
    double I_2n;

    double error;

    // normalize the values of a and b (change them if a > b)
    // in case a > b function will count -integral, so it's not mathematically correct
    // however, it is more logically acceptable and prevents inexpert users from errors
    if (a > b) {
        double temp = a;
        a = b;
        b = temp;
    }

    do {
        // double the number of partitions
        n = n * 2;

        // calculate the integral for the new number of partitions
        I_2n = calc_rectangles(f, a, b, n);

        // calculate the error using Runge's rule for rectangles (coefficient 1/3)
        error = fabs(I_n - I_2n) / 3.0;

        I_n = I_2n;

        // the loop continues as long as the error is greater than or equal to eps2
    } while (error >= eps2);

    return I_2n;
}
