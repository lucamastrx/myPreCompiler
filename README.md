# myPreCompiler

[![CI](https://github.com/lucamastrx/myPreCompiler/actions/workflows/ci.yml/badge.svg)](https://github.com/lucamastrx/myPreCompiler/actions/workflows/ci.yml)
![Language: C11](https://img.shields.io/badge/language-C11-blue)
![Platform: Linux](https://img.shields.io/badge/platform-Linux-lightgrey)

A simplified **C preprocessor written in C**. Given a C source file, it:

- **resolves `#include` directives**, recursively, replacing each one with the
  processed content of the included file (circular includes are detected);
- **removes every comment** (`//` and `/* */`, also across lines), ignoring
  comment markers inside string and character literals;
- **checks that declared variables have valid names** (for example `x-ray`,
  `5brothers` or `switch` are reported), learning user-defined types from
  `typedef` and `struct` along the way;
- **reports processing statistics**: variables checked, invalid names with
  file and line, comment lines removed, included files and sizes before and
  after processing.

It was written as a university group project; the original assignment is in
[docs/SPECIFICATION.md](docs/SPECIFICATION.md).

## Example

Given [`examples/main.c`](examples/main.c), which includes
[`examples/config.h`](examples/config.h):

```c
#include <stdio.h>
#include "config.h"

/* Global state */
int user_count = 0;
float average-age;              // invalid: '-' is not allowed

int main(void)
{
    User admin;                 /* the administrator */
    int 2nd_attempt = 0;        // invalid: starts with a digit
    char *greeting = "Hello // not a comment";

    printf("%s: %d users\n", greeting, user_count);
    return 0;
}
```

running `myPreCompiler -v main.c` prints the processed code on stdout:

```c
#include <stdio.h>

#define MAX_USERS 100

typedef struct {
    int id;
    char name[32];
} User;


int user_count = 0;
float average-age;

int main(void)
{
    User admin;
    int 2nd_attempt = 0;
    char *greeting = "Hello // not a comment";

    printf("%s: %d users\n", greeting, user_count);
    return 0;
}
```

and the statistics on stderr:

```text
=== myPreCompiler statistics ===
Variables checked        : 8
Invalid variable names   : 2
    main.c:6: 'average-age' (contains invalid characters)
    main.c:11: '2nd_attempt' (starts with a digit)
Comment lines removed    : 5
Included files           : 1
    config.h: 7 lines, 115 bytes
Input  (before)          : main.c: 16 lines, 396 bytes
Output (after)           : 22 lines, 315 bytes
```

`config.h` was expanded in place, while `<stdio.h>` was left untouched
because system headers are out of scope (see [Limitations](#limitations)).

## Building

Requirements: a C11 compiler (GCC or Clang), `make` and a POSIX system.
The project is developed and tested on Linux.

```sh
git clone https://github.com/lucamastrx/myPreCompiler.git
cd myPreCompiler
make                # builds bin/myPreCompiler
make test           # runs the test suite
```

Other targets:

| Command            | Description                                                   |
| ------------------ | ------------------------------------------------------------- |
| `make DEBUG=1`     | debug build without optimizations (`bin/myPreCompiler-debug`) |
| `make SANITIZE=1`  | build with AddressSanitizer and UBSan (`bin/myPreCompiler-asan`) |
| `make memcheck`    | run the test suite under Valgrind                             |
| `make install`     | install to `/usr/local/bin` (change with `PREFIX=...`)        |
| `make clean`       | remove build artifacts                                        |

## Usage

```text
myPreCompiler [-v] <input.c>
myPreCompiler -i <input.c> [-o <output>] [-v]
```

| Option            | Description                                      |
| ----------------- | ------------------------------------------------ |
| `-i`, `--in`      | input C file (required; may also be given alone) |
| `-o`, `--out`     | output file (default: standard output)           |
| `-v`, `--verbose` | print processing statistics to standard error    |
| `-h`, `--help`    | show the help message                            |

Long options also accept the `--in=file` / `--out=file` form.

Statistics go to **stderr**, so the processed code and the report can be
redirected separately:

```sh
myPreCompiler -v main.c > processed.c 2> report.txt
```

**Exit status:** `0` on success, `1` on error (invalid arguments, unreadable
or empty input, missing or circular include, write failure). Invalid variable
names are reported in the statistics but are not considered errors.

## How it works

```mermaid
flowchart LR
    A[Read file] --> B[Next line]
    B --> C[Remove comments]
    C --> D{include directive?}
    D -- yes --> E[Process the included file recursively]
    E --> B
    D -- no --> F[Learn typedef / struct types]
    F --> G[Write line to output]
    G --> H[Check declared variable names]
    H --> B
```

Each file is read into memory and processed line by line:

1. **Comment removal**: a small state machine tracks block comments
   across lines and string/character literals within a line. Comment text is
   replaced by spaces, so the code keeps its columns, and leftover trailing
   blanks are trimmed.
2. **Include resolution**: an `#include` is replaced by the processed
   content of the file, resolved relative to the including file. A stack of
   canonical paths (`realpath`) detects circular includes.
3. **Type learning**: `typedef` and `struct` definitions, also spanning
   several lines, add new type names to the regular expression that
   recognizes declarations, so that later declarations such as `User admin;`
   are recognized.
4. **Name validation**: each declared variable (`int a, *b = 2, c;`
   declares three) is checked against the C identifier rules: only letters,
   digits and underscores, no leading digit, not a reserved keyword.

The code is modular C11 with no global state: one context object holds the
state of a run. Memory is allocated dynamically and checked, and the test
suite runs clean under Valgrind and AddressSanitizer.

## Project structure

```text
.
├── src/
│   ├── main.c                          # entry point: options, I/O, exit status
│   ├── cli/                            # command-line parsing and help
│   ├── preprocessor/                   # processing loop and #include resolution
│   ├── comments/                       # comment removal state machine
│   ├── declarations/                   # declaration detection and name validation
│   ├── statistics/                     # statistics collection and report
│   └── utils/                          # checked allocation, file helpers, diagnostics
├── tests/
│   ├── run_tests.sh                    # end-to-end test runner
│   └── cases/                          # one directory per test case
├── examples/                           # the example shown above
├── docs/SPECIFICATION.md               # original assignment
├── .github/workflows/ci.yml            # continuous integration
└── Makefile
```

## Testing

`make test` runs [`tests/run_tests.sh`](tests/run_tests.sh), which:

- runs the program on every directory in [`tests/cases/`](tests/cases) and
  compares stdout, stderr and the exit code with the `expected_*` files
  stored next to the input;
- checks the command-line interface (option forms, `-o` versus stdout,
  invalid arguments).

| Test case          | What it covers                                                   |
| ------------------ | ---------------------------------------------------------------- |
| `instructor_1`, `instructor_2` | test files provided with the assignment              |
| `custom`           | the group's test: nested and empty includes, typedef/struct, fake comments inside strings |
| `declarations`     | initializers, multiple declarators, anonymous structs, quotes in literals |
| `system_headers`   | `<stdio.h>` kept, local `<header.h>` expanded                    |
| `unterminated_comment` | warning for a `/*` comment that is never closed              |
| `circular_include`, `missing_include`, `empty_input` | error handling             |

After an intentional change in the output, `tests/run_tests.sh --update
bin/myPreCompiler` regenerates the expected files; review the diff before
committing it.

[GitHub Actions](.github/workflows/ci.yml) builds the project with GCC and
Clang (warnings as errors) and runs the suite normally, with sanitizers and
under Valgrind on every push and pull request.

## Limitations

The program follows the assumptions of the [assignment](docs/SPECIFICATION.md)
and is not a complete C preprocessor:

- Variable declarations are found with regular expressions, line by line.
  This is a heuristic, not a C parser: unusual layouts (for example one
  declaration split over several lines) may not be recognized.
- Only `#include` is processed. Other directives (`#define`, `#ifdef`, …) are
  copied unchanged and macros are not expanded.
- Include guards are not evaluated, so a header included twice is expanded
  twice. Circular includes are reported as errors.
- Headers are looked up only next to the including file (no `-I` search
  paths). An `<header.h>` that is not found there is treated as a system
  header and left as is; a missing `"header.h"` is an error.

## Authors

- Luca Mastrantonio ([@lucamastrx](https://github.com/lucamastrx))
- Chiara Viberti ([@ChiaraVib](https://github.com/ChiaraVib))  
- Alain Niccolò Manieri ([@manieri-1764571](https://github.com/manieri-1764571))

Developed as a group project for the Operating Systems course at Sapienza University of Rome (2025).
