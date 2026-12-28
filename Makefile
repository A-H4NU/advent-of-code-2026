CC := clang
BASE_CFLAGS := -std=c23 -Wall -Wextra -Wpedantic -Iinclude
CFLAGS ?= -O2
DEBUG_CFLAGS := -g -O0 -fsanitize=address,undefined -fno-sanitize=null,pointer-overflow -fno-omit-frame-pointer
LDFLAGS ?= -lm

BUILD_DIR := build
HDRS := $(wildcard include/*.h)
DAYS := $(notdir $(wildcard days/day*))

.PHONY: all debug-all clean

all: $(addprefix $(BUILD_DIR)/,$(DAYS))
debug-all: $(addsuffix -debug,$(addprefix $(BUILD_DIR)/,$(DAYS)))

.SECONDEXPANSION:

$(BUILD_DIR)/day%-debug: $$(wildcard days/day%/*.c days/day%/*.h) $(HDRS) Makefile
	@test -n "$(wildcard days/day$*/*.c)" || { echo "Error: No C sources in days/day$*. Run 'just new $*' first." >&2; exit 1; }
	@mkdir -p $(BUILD_DIR)
	$(CC) $(BASE_CFLAGS) $(DEBUG_CFLAGS) -DDAY_DIR='"days/day$*"' $(wildcard days/day$*/*.c) -o $@ $(LDFLAGS)

$(BUILD_DIR)/day%: $$(wildcard days/day%/*.c days/day%/*.h) $(HDRS) Makefile
	@test -n "$(wildcard days/day$*/*.c)" || { echo "Error: No C sources in days/day$*. Run 'just new $*' first." >&2; exit 1; }
	@mkdir -p $(BUILD_DIR)
	$(CC) $(BASE_CFLAGS) $(CFLAGS) -DDAY_DIR='"days/day$*"' $(wildcard days/day$*/*.c) -o $@ $(LDFLAGS)

build-%: $(BUILD_DIR)/%
	@:

days/day%/input.txt:
	@./scripts/fetch_input.sh $*

clean:
	rm -rf $(BUILD_DIR)
