#include "aoc.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static int
c2n (char c) {
    switch (c) {
    case 'r':
        return 6;
    case 'o':
        return 1;
    case 'y':
        return 2;
    case 'g':
        return 3;
    case 'b':
        return 4;
    case 'v':
        return 5;
    default:
        exit (1);
    }
}

static size_t
solve_part1 (char const *input) {
    size_t curr_pos = 0;
    int curr_col = 6;

    char curr_ch = 0;
    while ((curr_ch = *input++)) {
        int next_col = c2n (curr_ch);
        size_t to_move = (size_t)((next_col - curr_col + 6) % 6);
        if (!to_move)
            to_move += 6;

        curr_pos += to_move;
        curr_col = next_col;
    }
    return curr_pos;
}

static size_t
solve_part2 (char const *input) {
    size_t arr[7] = {};
    char curr_ch = 0;
    while ((curr_ch = *input++)) {
        arr[c2n (curr_ch)]++;
    }
    int last_col = 6;
    size_t res = 0;
    for (int col = 6; col > 0; --col) {
        if (!arr[col])
            continue;
        res += (col == last_col ? 6 : (6 + col - last_col)) + 6 * (arr[col] - 1);
        last_col = col;
    }
    return res;
}

int
main (int argc, char **argv) {
    char path_buf[256];
    char const *path = aoc_resolve_input_path (argc, argv, path_buf, sizeof (path_buf));
    char *input = aoc_read_file (path, nullptr);
    if (input == nullptr) {
        return EXIT_FAILURE;
    }

    printf ("Part 1: %llu\n", (unsigned long long)solve_part1 (input));
    printf ("Part 2: %llu\n", (unsigned long long)solve_part2 (input));

    free (input);
    return EXIT_SUCCESS;
}
