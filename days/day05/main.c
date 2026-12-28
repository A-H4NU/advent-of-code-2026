#include "aoc.h"
#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum { APPEND, MULT, DIV, REPLACE, OCT, BKSP } ButtonTag;

typedef struct {
    ButtonTag tag;
    union {
        uint32_t number;
        struct {
            uint32_t from, to;
        } replace;
    } as;
} Button;

void
push_button (uint32_t *curr_num, Button button) {
    switch (button.tag) {
    case APPEND: {
        if (*curr_num < 1000)
            *curr_num = *curr_num * 10 + button.as.number;
        break;
    }
    case MULT:
        if (*curr_num * button.as.number < 10000)
            *curr_num *= button.as.number;
        break;
    case DIV:
        *curr_num /= button.as.number;
        break;
    case REPLACE: {
        char buf[11];
        size_t len = sprintf (buf, "%u", *curr_num);
        for (size_t i = 0; i < len; ++i) {
            if ((uint32_t)buf[i] == button.as.replace.from + 48)
                buf[i] = (char)(button.as.replace.to + 48);
        }
        assert (sscanf (buf, "%u", curr_num) == 1);
        break;
    }
    case OCT: {
        uint32_t orig_num = *curr_num;
        char buf[12];
        sprintf (buf, "%o", *curr_num);
        assert (sscanf (buf, "%u", curr_num) == 1);
        if (*curr_num >= 10000)
            *curr_num = orig_num;
        break;
    }
    case BKSP:
        *curr_num /= 10;
        break;
    }
}

Button *
get_buttons (char const *input, size_t len) {
    char const *const end = input + len;
    Button *a = nullptr;
    while (input < end) {
        size_t this_len = strcspn (input, " ");
        assert (input[0] == '[' && input[this_len - 1] == ']');
        Button b;
        switch (input[1]) {
        case '*': {
            b.tag = MULT;
            int res = sscanf (input + 2, "%u", &b.as.number);
            assert (res == 1);
            break;
        }
        case '/': {
            b.tag = DIV;
            int res = sscanf (input + 2, "%u", &b.as.number);
            assert (res == 1);
            break;
        }
        case 'o':
            assert (input[2] == 'c' && input[3] == 't');
            b.tag = OCT;
            break;
        case 'b':
            assert (input[2] == 'k' && input[3] == 's' && input[4] == 'p');
            b.tag = BKSP;
            break;
        default:
            if (memchr (input, '-', this_len)) {
                b.tag = REPLACE;
                int res = sscanf (input + 1, "%u->%u]", &b.as.replace.from, &b.as.replace.to);
                assert (res == 2 && b.as.replace.from < 10 && b.as.replace.to < 10);
            }
            else {
                b.tag = APPEND;
                int res = sscanf (input + 1, "%u]", &b.as.number);
                assert (res == 1 && b.as.number < 10);
            }
        }
        arrput (a, b);
        input += this_len + 1;
    }
    return a;
}

static uint64_t
solve_common (Button const *const buttons, uint32_t const max_presses) {
    size_t num_buttons = arrlenu (buttons);

    typedef struct {
        uint32_t key;
    } entry;
    typedef struct {
        uint32_t num;
        uint32_t steps;
    } pair;
    entry *hs = nullptr;
    pair *stack = nullptr;

    hmputs (hs, (entry){ 0 });
    pair zero = { 0, 0 };
    arrput (stack, zero);

    while (arrlenu (stack) > 0) {
        pair curr_num = arrpop (stack);
        for (size_t i = 0; i < num_buttons; ++i) {
            entry num = { curr_num.num };
            push_button (&num.key, buttons[i]);
            if (curr_num.steps + 1 < max_presses && hmgeti (hs, num.key) == -1) {
                pair new = { num.key, curr_num.steps + 1 };
                arrput (stack, new);
            }
            hmputs (hs, num);
        }
    }

    size_t hlen = hmlen (hs);
    uint64_t res = 0;
    for (size_t i = 0; i < hlen; ++i) {
        res += hs[i].key;
    }

    arrfree (stack);
    hmfree (hs);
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

    Button *buttons = get_buttons (input, len);

    printf ("Part 1: %llu\n", (unsigned long long)solve_common (buttons, 3));
    printf ("Part 2: %llu\n", (unsigned long long)solve_common (buttons, UINT32_MAX));

    arrfree (buttons);
    free (input);
    return EXIT_SUCCESS;
}
