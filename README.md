# Advent of Code 2026

My solutions for [Advent of Code 2026](https://adventofcode.com/2026), written
in Pure C (C23).

## Setup

This project uses `scripts/fetch_input.sh` (invoked via `just` and `make`) to
automatically download puzzle inputs. All `days/*/input.txt` files are excluded
from the repository since [the input files are owned by Eric
Wastl](https://adventofcode.com/2026/about#faq_copying). To enable automatic
downloading, follow these steps:

1. Ensure `clang`, `make`, `just`, and `curl` are installed and available in
   your system's `PATH`.
1. Get your session cookie from the Advent of Code website.
    * Log in to Advent of Code.
    * Open your browser's developer tools (F12).
    * Go to the "Storage" or "Application" tab.
    * Find the `session` cookie and copy its value.
1. Create a `.env` file in the root of the project.
1. Add your session cookie (and optional `User-Agent`) to the `.env` file:

    ```env
    AOC_SESSION=your_long_session_cookie_string_here
    AOC_USER_AGENT="github.com/yourname/advent-of-code-2026 by you@example.com"
    ```

When you scaffold or run a day (e.g., via `just new`, `just run`, or
`just debug`), `scripts/fetch_input.sh` downloads `days/dayXX/input.txt` using
`curl` if it is missing. Pass `--force` to `just fetch` to re-download it.

## Running Solutions

To scaffold a new day (`1`–`12`):

```bash
just new 1
```

To build and run the solution for a specific day:

```bash
just run <day>          # compile (-O2), fetch input if missing, and run (timed)
just run-sample <day>   # compile (-O2) and run against sample.txt
just debug <day>        # compile with ASan+UBSan, fetch input if missing, and run
just debug-sample <day> # compile with ASan+UBSan and run against sample.txt
just build-all          # incrementally compile all existing days
just clean              # remove build/ artifacts
```

Example:

```bash
just run 1
```
