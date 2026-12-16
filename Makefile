# ---------------------------------------------------------------------------
# myPreCompiler - build configuration
#
#   make                 release build      -> bin/myPreCompiler
#   make DEBUG=1         debug build        -> bin/myPreCompiler-debug
#   make SANITIZE=1      ASan + UBSan build -> bin/myPreCompiler-asan
#   make WERROR=1        treat compiler warnings as errors (used in CI)
#   make test            build and run the test suite
#   make memcheck        run the test suite under Valgrind
#   make install         install to $(PREFIX)/bin (default /usr/local)
#   make clean           remove build artifacts
# ---------------------------------------------------------------------------

CC       ?= cc
PREFIX   ?= /usr/local
SRC_DIR  := src
BIN_DIR  := bin

# Flags required by the project. CFLAGS/CPPFLAGS/LDFLAGS given on the
# command line are appended, so they can add options without losing these.
STD_FLAGS  := -std=c11
WARN_FLAGS := -Wall -Wextra -Wpedantic -Wshadow -Wformat=2
DEFINES    := -D_XOPEN_SOURCE=700

ifeq ($(WERROR),1)
  WARN_FLAGS += -Werror
endif

ifeq ($(SANITIZE),1)
  MODE_FLAGS := -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer
  BUILD_DIR  := build/asan
  TARGET     := $(BIN_DIR)/myPreCompiler-asan
else ifeq ($(DEBUG),1)
  MODE_FLAGS := -O0 -g3
  BUILD_DIR  := build/debug
  TARGET     := $(BIN_DIR)/myPreCompiler-debug
else
  MODE_FLAGS := -O2
  BUILD_DIR  := build/release
  TARGET     := $(BIN_DIR)/myPreCompiler
endif

ALL_CPPFLAGS := -I$(SRC_DIR) $(DEFINES) -MMD -MP $(CPPFLAGS)
ALL_CFLAGS   := $(STD_FLAGS) $(WARN_FLAGS) $(MODE_FLAGS) $(CFLAGS)

SRCS := $(shell find $(SRC_DIR) -name '*.c')
OBJS := $(SRCS:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

.PHONY: all test memcheck install clean

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(@D)
	$(CC) $(ALL_CFLAGS) $(LDFLAGS) $^ -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(ALL_CPPFLAGS) $(ALL_CFLAGS) -c $< -o $@

test: $(TARGET)
	@./tests/run_tests.sh $(TARGET)

memcheck: $(TARGET)
	@VALGRIND=1 ./tests/run_tests.sh $(TARGET)

install: $(TARGET)
	install -d $(DESTDIR)$(PREFIX)/bin
	install -m 755 $(TARGET) $(DESTDIR)$(PREFIX)/bin/myPreCompiler

clean:
	rm -rf build $(BIN_DIR)

-include $(DEPS)
