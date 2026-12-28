#include "aoc.h"
#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static uint64_t
solve_part1 (char const *input, size_t len) {
    (void)input;
    (void)len;
    return 0;
}

static uint64_t
solve_part2 (char const *input, size_t len) {
    (void)input;
    (void)len;
    return 0;
}

int
main (int argc, char **argv) {
    char path_buf[256];
    char const *path = aoc_resolve_input_path (argc, argv, path_buf, sizeof (path_buf));
    size_t len = 0;
    char *input = aoc_read_file (path, &len);
    if (input == nullptr) {
        return EXIT_FAILURE;
    }

    printf ("Part 1: %llu\n", (unsigned long long)solve_part1 (input, len));
    printf ("Part 2: %llu\n", (unsigned long long)solve_part2 (input, len));

    free (input);
    return EXIT_SUCCESS;
}
