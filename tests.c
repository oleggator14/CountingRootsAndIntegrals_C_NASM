#include "area.h"
#include <math.h>
#include <stdio.h>

// static test functions and derivatives

static double test_f1(double x) { return 2 * x - 5; }

static double test_df1(double x) { return 2; }

static double test_f2(double x) { return 1 + 4 / x; }

static double test_df2(double x) { return -4 / (x * x); }

static double test_f3(double x) { return (x - 1) * (x - 1) * (x - 1); }

static double test_df3(double x) { return 3 * (x - 1) * (x - 1); }

// function routers

static func get_test_func(int id) {
    switch (id) {
    case 1:
        return test_f1;
    case 2:
        return test_f2;
    case 3:
        return test_f3;
    default:
        return NULL;
    }
}

static func get_test_derivative(int id) {
    switch (id) {
    case 1:
        return test_df1;
    case 2:
        return test_df2;
    case 3:
        return test_df3;
    default:
        return NULL;
    }
}

void run_root_test(const char *args) {
    // IDs of the functions
    int id1, id2;

    // functions
    func f1;
    func f2;
    func df1;
    func df2;

    double a, b;
    double eps;
    double R;
    double result; // result of root
    double Eabs;   // absolute error
    double Erel;   // relative error

    // get the CLI arguments
    if (sscanf(args, "%d:%d:%lf:%lf:%lf:%lf", &id1, &id2, &a, &b, &eps, &R) != 6) {
        printf("Test format error.");
        return;
    }

    // normalize the values of a and b (change them if a > b)
    if (a > b) {
        double temp = a;
        a = b;
        b = temp;
    }

    // get the functions from IDs and check the correctness
    f1 = get_test_func(id1);
    f2 = get_test_func(id2);
    df1 = get_test_derivative(id1);
    df2 = get_test_derivative(id2);

    if (!f1 || !f2 || !df1 || !df2) {
        printf("Test function ID not found.\n");
        return;
    }

    // count the result and errors
    result = root(f1, f2, df1, df2, a, b, eps);

    Eabs = fabs(result - R);
    Erel = (fabs(R) > 1e-9) ? (Eabs / fabs(R)) : Eabs;

    printf("Result: %lf\nAbs error: %lf\nRel error: %lf\n", result, Eabs, Erel);
}

void run_integral_test(const char *args) {
    int id; // ID of the function
    func f; // function
    double a, b;
    double eps;
    double R;
    double result; // result of integral
    double Eabs;   // absolute error
    double Erel;   // relative error

    // get the CLI arguments
    if (sscanf(args, "%d:%lf:%lf:%lf:%lf", &id, &a, &b, &eps, &R) != 5) {
        printf("Test format error.");
        return;
    }

    // normalize the values of a and b (change them if a > b)
    if (a > b) {
        double temp = a;
        a = b;
        b = temp;
    }

    // get the function from ID and check the correctness
    f = get_test_func(id);

    if (!f) {
        printf("Test function ID not found.\n");
        return;
    }

    // count the result and errors
    result = integral(f, a, b, eps);

    Eabs = fabs(result - R);
    Erel = (fabs(R) > 1e-9) ? (Eabs / fabs(R)) : Eabs;

    printf("Result: %lf\nAbs error: %lf\nRel error: %lf\n", result, Eabs, Erel);
}
