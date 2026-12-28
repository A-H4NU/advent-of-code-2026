# List available recipes
default:
    @{{ just_executable() }} --list

# Scaffold days/dayXX/{main.c,sample.txt} and download input.txt
[arg("day", pattern="^(0?[1-9]|1[0-2])$")]
new day:
    mkdir -p days/day{{ replace_regex(day, "^([1-9])$", "0$1") }}
    [ -f days/day{{ replace_regex(day, "^([1-9])$", "0$1") }}/main.c ] || cp template/main.c days/day{{ replace_regex(day, "^([1-9])$", "0$1") }}/main.c
    touch days/day{{ replace_regex(day, "^([1-9])$", "0$1") }}/sample.txt
    ./scripts/fetch_input.sh {{ day }}

# Download days/dayXX/input.txt (pass --force to overwrite)
[arg("day", pattern="^(0?[1-9]|1[0-2])$")]
fetch day *flags:
    ./scripts/fetch_input.sh {{ day }} {{ flags }}

# Compile release binary (build/dayXX)
[arg("day", pattern="^(0?[1-9]|1[0-2])$")]
build day:
    make --no-print-directory build-day{{ replace_regex(day, "^([1-9])$", "0$1") }}

# Compile debug binary with ASan+UBSan (build/dayXX-debug)
[arg("day", pattern="^(0?[1-9]|1[0-2])$")]
build-debug day:
    make --no-print-directory build-day{{ replace_regex(day, "^([1-9])$", "0$1") }}-debug

# Compile all existing days
build-all:
    make --no-print-directory all

# Auto-fetch input.txt, compile (-O2), and run
[arg("day", pattern="^(0?[1-9]|1[0-2])$")]
run day: (build day) (fetch day)
    time ./build/day{{ replace_regex(day, "^([1-9])$", "0$1") }} days/day{{ replace_regex(day, "^([1-9])$", "0$1") }}/input.txt

# Compile (-O2) and run against days/dayXX/sample.txt
[arg("day", pattern="^(0?[1-9]|1[0-2])$")]
run-sample day: (build day)
    ./build/day{{ replace_regex(day, "^([1-9])$", "0$1") }} days/day{{ replace_regex(day, "^([1-9])$", "0$1") }}/sample.txt

# Auto-fetch input.txt, compile with ASan+UBSan, and run
[arg("day", pattern="^(0?[1-9]|1[0-2])$")]
debug day: (build-debug day) (fetch day)
    ASAN_OPTIONS="detect_leaks=0${ASAN_OPTIONS:+:${ASAN_OPTIONS}}" ./build/day{{ replace_regex(day, "^([1-9])$", "0$1") }}-debug days/day{{ replace_regex(day, "^([1-9])$", "0$1") }}/input.txt

# Compile with ASan+UBSan and run against days/dayXX/sample.txt
[arg("day", pattern="^(0?[1-9]|1[0-2])$")]
debug-sample day: (build-debug day)
    ASAN_OPTIONS="detect_leaks=0${ASAN_OPTIONS:+:${ASAN_OPTIONS}}" ./build/day{{ replace_regex(day, "^([1-9])$", "0$1") }}-debug days/day{{ replace_regex(day, "^([1-9])$", "0$1") }}/sample.txt

# Remove build/ artifacts
clean:
    rm -rf build
