#include "aoc.h"
#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

struct kv {
    int key;
    int value;
};

int
kv_cmp1 (void const *a1, void const *b1) {
    struct kv const *a = a1, *b = b1;
    return a->value == b->value ? 0 : a->value > b->value ? -1 : 1;
}

int
kv_cmp2 (void const *a1, void const *b1) {
    struct kv const *a = a1, *b = b1;
    return a->value == b->value ? 0 : a->value > b->value ? 1 : -1;
}

struct kv *
common_part (char const *input, size_t len) {
    struct kv *hash = nullptr;
    hmdefault (hash, 0);

    char const *p = input;
    char const *limit = input + len;
    while (p < limit) {
        char *end = nullptr;
        errno = 0;
        long val = strtol (p, &end, 10);

        if (end == p || (*end != '\n' && *end != '\0') || errno == ERANGE) {
            hmfree (hash);
            return nullptr;
        }

        int num = (int)val;
        int cnt = hmget (hash, num) + 1;
        hmput (hash, num, cnt);
        p = (*end == '\n') ? end + 1 : end;
    }

    size_t n = hmlenu (hash);
    if (n < 3) {
        hmfree (hash);
        return nullptr;
    }

    return hash;
}

static int64_t
solve_part1 (char const *input, size_t len) {
    struct kv *hash = common_part (input, len);
    if (!hash)
        return -1;
    qsort (hash, hmlenu (hash), sizeof (struct kv), kv_cmp1);
    int64_t res = (int64_t)hash[0].key * hash[1].key * hash[2].key;
    hmfree (hash);
    return res;
}

static int64_t
solve_part2 (const char *input, size_t len) {
    struct kv *hash = common_part (input, len);
    if (!hash)
        return -1;
    qsort (hash, hmlenu (hash), sizeof (struct kv), kv_cmp2);
    int64_t res = (int64_t)hash[0].key * hash[1].key * hash[2].key;
    hmfree (hash);
    return res;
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

    printf ("Part 1: %lld\n", (long long)solve_part1 (input, len));
    printf ("Part 2: %lld\n", (long long)solve_part2 (input, len));

    free (input);
    return EXIT_SUCCESS;
}
