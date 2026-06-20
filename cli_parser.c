#include "area.h"
#include <stddef.h>
#include <getopt.h>

AppConfig parse_args(int argc, char *argv[]) {
    AppConfig config = {0}; // default values of the config
    int opt;                // returning value of getopt_long

    // short and long options of the CLI
    const char *shortopts = "hriR:I:";

    const struct option longopts[] = {{"help", 0, NULL, 'h'},          {"root", 0, NULL, 'r'},
                                      {"iterations", 0, NULL, 'i'},    {"test-root", 1, NULL, 'R'},
                                      {"test-integral", 1, NULL, 'I'}, {0, 0, 0, 0}};

    // get CLI args one-by-one
    while ((opt = getopt_long(argc, argv, shortopts, longopts, NULL)) != -1) {
        switch (opt) {
        case 'h':
            config.show_help = 1;
            break;
        case 'r':
            config.show_roots = 1;
            break;
        case 'i':
            config.show_iterations = 1;
            break;
        case 'R':
            config.test_root_args = optarg;
            break;
        case 'I':
            config.test_integral_args = optarg;
            break;
        case '?':
            // error when the option is not supported
            config.parse_error = 1;
            break;
        default:
            // error when the option is supported but not implemented
            config.parse_error = 2;
            break;
        }
    }

    return config;
}
