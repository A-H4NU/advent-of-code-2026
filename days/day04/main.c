#include "aoc.h"
#include <__stddef_unreachable.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static size_t
solve_part1 (char const *input, size_t len) {
    char const *const end = input + len;
    size_t res = 0;
    while (input < end) {
        size_t len = strcspn (input, "\n");
        char *cand = (char *)calloc (len + 1, 1);
        for (size_t cand_len = 1; cand_len <= len; ++cand_len) {
            bool fail = false;
            for (size_t i = 0; i < len; ++i) {
                if (input[i] == '?')
                    continue;
                size_t idx = i % cand_len;
                if (!cand[idx]) {
                    cand[idx] = input[i];
                }
                else if (cand[idx] != input[i]) {
                    fail = true;
                    memset (cand, 0, len + 1);
                    break;
                }
            }
            if (!fail) {
                res += cand_len;
                break;
            }
        }
        free (cand);
        input += len + 1;
    }
    return res;
}

static int64_t
solve_part2 (char const *input, size_t len) {
    char *cand = (char *)calloc (len + 1, 1);
    for (size_t cand_len = 1; cand_len <= len; ++cand_len) {
        bool fail = false;
        size_t num_lf = 0;
        for (size_t i = 0; i < len; ++i) {
            if (input[i] == '?')
                continue;
            if (input[i] == '\n') {
                num_lf++;
                continue;
            }
            size_t idx = (i - num_lf) % cand_len;
            if (!cand[idx]) {
                cand[idx] = input[i];
            }
            else if (cand[idx] != input[i]) {
                fail = true;
                memset (cand, 0, len + 1);
                break;
            }
        }
        if (!fail) {
            free (cand);
            return cand_len;
        }
    }
    unreachable ();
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
