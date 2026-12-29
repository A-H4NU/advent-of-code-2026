#ifndef AOC_H
#define AOC_H

#include <ctype.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef DAY_DIR
#define DAY_DIR "."
#endif

typedef int32_t i32;
typedef int64_t i64;
typedef uint32_t u32;
typedef uint64_t u64;

static inline char const *
aoc_resolve_input_path (int argc, char **argv, char *buf, size_t buf_size) {
    char const *arg = (argc > 1) ? argv[1] : "input.txt";
    if (strcmp (arg, "input.txt") == 0 || strcmp (arg, "sample.txt") == 0) {
        FILE *fp = fopen (arg, "rb");
        if (fp != nullptr) {
            fclose (fp);
            return arg;
        }
        snprintf (buf, buf_size, "%s/%s", DAY_DIR, arg);
        return buf;
    }
    return arg;
}

static inline char *
aoc_read_file (const char *path, size_t *out_len) {
    FILE *fp = fopen (path, "rb");
    if (fp == nullptr) {
        perror (path);
        return nullptr;
    }

    if (fseek (fp, 0, SEEK_END) != 0) {
        perror ("fseek");
        fclose (fp);
        return nullptr;
    }

    long size = ftell (fp);
    if (size < 0) {
        perror ("ftell");
        fclose (fp);
        return nullptr;
    }
    rewind (fp);

    size_t len = (size_t)size;
    char *buf = (char *)malloc (len + 1);
    if (buf == nullptr) {
        perror ("malloc");
        fclose (fp);
        return nullptr;
    }

    size_t read_n = fread (buf, 1, len, fp);
    if (read_n != len && ferror (fp)) {
        perror ("fread");
        free (buf);
        fclose (fp);
        return nullptr;
    }
    fclose (fp);

    while (read_n > 0 && isspace ((unsigned char)buf[read_n - 1])) {
        --read_n;
    }

    buf[read_n] = '\0';
    if (out_len != nullptr) {
        *out_len = read_n;
    }
    return buf;
}

#endif
