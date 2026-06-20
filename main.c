#include "area.h"
#include <stdio.h>
#include <math.h>

struct interval {
    double left;
    double right;
} seg1 = {-1, -0.01}, seg2 = {-5, -3}, seg3 = {-2, -1};

static void print_help(char *msg) {
    printf("Usage: %s [options]\n"
           "\nOptions:\n"
           "  -h, --help                 Print this tutorial and exit.\n"
           "  -r, --root                 Print the abscissas of the intersection points of the curves.\n"
           "  -i, --iterations           Print the number of iterations required to find the roots.\n"
           "  -R, --test-root ARGS       Test the root function with arguments F1:F2:A:B:E:R\n"
           "                               F1, F2 - IDs of the functions to test\n"
           "                               A, B   - endpoints of the interval [a, b]\n"
           "                               E      - precision (eps1)\n"
           "                               R      - expected correct answer\n"
           "                             Prints calculated result, absolute and relative errors.\n"
           "  -I, --test-integral ARGS   Test the integral function with arguments F:A:B:E:R\n"
           "                               F      - ID of the function to test\n"
           "                               A, B   - limits of integration [a, b]\n"
           "                               E      - precision (eps2)\n"
           "                               R      - expected correct answer\n"
           "                             Prints calculated result, absolute and relative errors.\n"
           "\nAvailable functions for testing:\n"
           "  1: y = 2x - 5\n"
           "  2: y = 1 + 4/x\n"
           "  3: y = (x - 1)^3\n",
           msg);
}

int main(int argc, char *argv[]) {
    // program configuration from the command line
    AppConfig config = parse_args(argc, argv);

    // precisions for math methods
    double eps1;
    double eps2;

    // intersection abscissas (roots)
    double x12;
    double x13;
    double x23;

    // counters for iterations required to find each root
    int it12;
    int it13;
    int it23;

    // result
    double total_area;

    // --- Error handling ---
    if (config.parse_error == 1) {
        printf("Use ./program --help for available options\n");
        return 1;
    } else if (config.parse_error == 2) {
        printf("Option is not supported yet\n");
        return 1;
    }

    // --- Early exits ---
    if (config.show_help) {
        print_help(argv[0]);
        return 0;
    }

    if (config.test_root_args != NULL) {
        run_root_test(config.test_root_args);
        return 0;
    }

    if (config.test_integral_args != NULL) {
        run_integral_test(config.test_integral_args);
        return 0;
    }

    // --- Setting appropriate values ---
    eps1 = 0.0001;
    eps2 = 0.0001;

    // --- Calculate roots ---
    x12 = root(f1, f2, df1, df2, seg1.left, seg1.right, eps1);
    it12 = root_iterations;
    x13 = root(f1, f3, df1, df3, seg2.left, seg2.right, eps1);
    it13 = root_iterations;
    x23 = root(f2, f3, df2, df3, seg3.left, seg3.right, eps1);
    it23 = root_iterations;

    total_area = -1; // fallback value

    // --- Optional CLI outputs ---
    if (config.show_roots) {
        printf("f1 and f2 intersection: %lf\nf1 and f3 intersection: %lf\nf2 and f3 intersection: %lf\n", x12, x13,
               x23);
    }

    if (config.show_iterations) {
        printf("f1 and f2 root iterations: %d\nf1 and f3 root iterations: %d\nf2 and f3 root iterations: %d\n", it12,
               it13, it23);
    }

    // --- Area calculation ---
    // find the middle point to split the area correctly
    // count one integral on the full interval and two on the parts
    // subtract two small from the big one and get the absolute value (area >= 0)
    if ((x12 < x13 && x13 < x23) || (x23 < x13 && x13 < x12)) {
        total_area = fabs(integral(f2, x12, x23, eps2) - integral(f1, x12, x13, eps2) - integral(f3, x13, x23, eps2));
    } else if ((x12 < x23 && x23 < x13) || (x13 < x23 && x23 < x12)) {
        total_area = fabs(integral(f1, x12, x13, eps2) - integral(f2, x12, x23, eps2) - integral(f3, x13, x23, eps2));
    } else if ((x13 < x12 && x12 < x23) || (x23 < x12 && x12 < x13)) {
        total_area = fabs(integral(f3, x13, x23, eps2) - integral(f1, x12, x13, eps2) - integral(f2, x12, x23, eps2));
    }

    // --- Final result ---
    printf("Total area: %.7lf\n", total_area);

    return 0;
}
