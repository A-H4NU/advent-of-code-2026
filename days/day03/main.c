#include "aoc.h"

#include <assert.h>
#include <memory.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    u32 x, y;
} point;

typedef struct {
    u32 rows, cols;
    uint8_t *base;
} byte2d;

uint8_t *
at (byte2d *const grid, u32 row, u32 col) {
    assert (row < grid->rows && col < grid->cols);
    return &grid->base[grid->cols * row + col];
}

static byte2d
get_grid (char const *input) {
    u32 n_cols = 0;
    char const *p = input;
    for (; *p++ != '\n'; n_cols++)
        ;

    p = input;
    byte2d res = { n_cols, n_cols, (uint8_t *)calloc (n_cols * n_cols, sizeof (uint8_t)) };
    if (!res.base)
        perror ("calloc");
    u32 x = 0, y = 0;
    for (; *p; ++p) {
        if (*p == '\n') {
            ++x;
            y = 0;
            continue;
        }
        if (*p == '#') {
            *at (&res, x, y) = 1;
        }
        ++y;
    }

    return res;
}

static u64
solve_part1 (byte2d *grid) {
    u64 res = 0;

    for (u32 x = 0; x < grid->rows; ++x) {
        for (u32 y = 0; y < grid->cols; ++y) {
            if (!*at (grid, x, y))
                continue;
            for (u32 y2 = y + 1; y2 < grid->cols && x + (y2 - y) < grid->rows; ++y2) {
                if (!*at (grid, x, y2))
                    continue;
                u32 side = y2 - y;
                if (*at (grid, x + side, y) && *at (grid, x + side, y2))
                    ++res;
            }
        }
    }

    return res;
}

static u64
solve_part2 (byte2d *grid) {
    u64 res = 0;

    for (u32 x1 = 0; x1 < grid->rows; ++x1) {
        for (u32 y1 = 0; y1 < grid->cols; ++y1) {
            if (!*at (grid, x1, y1))
                continue;
            for (u32 x2 = x1 + 1; x2 < grid->rows; ++x2) {
                for (u32 y2 = y1; y2 < grid->cols; ++y2) {
                    if (!*at (grid, x2, y2))
                        continue;
                    u32 dx = x2 - x1, dy = y2 - y1;
                    if (x1 + dy >= grid->rows || x2 + dy >= grid->rows || y1 < dx || y2 < dx)
                        continue;
                    u32 x3 = x1 + dy, y3 = y1 - dx;
                    u32 x4 = x2 + dy, y4 = y2 - dx;

                    if (*at (grid, x3, y3) && *at (grid, x4, y4))
                        ++res;
                }
            }
        }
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

    byte2d grid = get_grid (input);

    printf ("Part 1: %llu\n", (unsigned long long)solve_part1 (&grid));
    printf ("Part 2: %llu\n", (unsigned long long)solve_part2 (&grid));

    free (grid.base);
    free (input);
    return EXIT_SUCCESS;
}
