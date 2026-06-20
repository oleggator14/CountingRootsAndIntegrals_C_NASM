#ifndef AREA_H
#define AREA_H

/* 1. USER DATA TYPES */

// Function pointer
typedef double (*func)(double);

// Config of a parsed command line
typedef struct {
    int show_help;
    int show_roots;
    int show_iterations;

    char *test_root_args;
    char *test_integral_args;

    int parse_error;
} AppConfig;

/* 2. GLOBAL STATE */

// Root iterations counter
extern int root_iterations;

/* 3. MODULE INTERFACES */

// Math functions and derivatives --- calc_func.asm ---
extern double f1(double x);
extern double f2(double x);
extern double f3(double x);

extern double df1(double x);
extern double df2(double x);
extern double df3(double x);

// Math algorithms --- math_methods.c ---
double root(func f, func g, func df, func dg, double a, double b, double eps1);
double integral(func f, double a, double b, double eps2);

// Argument parser --- cli_parser.c ---
AppConfig parse_args(int argc, char *argv[]);

// Test functions --- tests.c ---
void run_root_test(const char *args);
void run_integral_test(const char *args);

#endif
