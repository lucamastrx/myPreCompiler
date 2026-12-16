# ---------------------------------------------------------------------------
# myPreCompiler - build configuration
#
#   make                 release build      -> bin/myPreCompiler
#   make DEBUG=1         debug build        -> bin/myPreCompiler-debug
#   make SANITIZE=1      ASan + UBSan build -> bin/myPreCompiler-asan
#   make test            build and run the test suite
#   make memcheck        run the test suite under Valgrind
#   make install         install to $(PREFIX)/bin (default /usr/local)
#   make clean           remove build artifacts
# ---------------------------------------------------------------------------

CC       ?= cc
PREFIX   ?= /usr/local
SRC_DIR  := src
BIN_DIR  := bin

CPPFLAGS += -I$(SRC_DIR) -D_POSIX_C_SOURCE=200809L -MMD -MP
CFLAGS   += -std=c11 -Wall -Wextra -Wpedantic -Wshadow -Wformat=2

ifeq ($(SANITIZE),1)
  CFLAGS    += -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer
  LDFLAGS   += -fsanitize=address,undefined
  BUILD_DIR := build/asan
  TARGET    := $(BIN_DIR)/myPreCompiler-asan
else ifeq ($(DEBUG),1)
  CFLAGS    += -O0 -g3
  BUILD_DIR := build/debug
  TARGET    := $(BIN_DIR)/myPreCompiler-debug
else
  CFLAGS    += -O2
  BUILD_DIR := build/release
  TARGET    := $(BIN_DIR)/myPreCompiler
endif

SRCS := $(shell find $(SRC_DIR) -name '*.c')
OBJS := $(SRCS:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

.PHONY: all test memcheck install clean

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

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
