# Assignment specification

This is the original project assignment (translated from Italian). The
[README](../README.md) describes how the implementation meets it and where it
goes beyond it.

## Goal

Develop an application that, given a file containing C code, processes it as
follows:

1. resolves the `#include` directives, i.e. includes the content of the files
   named by each directive;
2. checks whether variables were declared with an invalid name, i.e. invalid
   identifiers (e.g. `x-ray`, `two&four`, `5brothers`);
3. removes all comments;
4. produces an output file containing the modified code, i.e. the input file
   expanded with its includes and without comments;
5. produces the processing statistics listed in the *Specification* section.

## Assumptions

It can be assumed that:

1. the files included with `#include` are stored in the current working
   directory;
2. the input file contains only the code of the `main` function and no other
   functions;
3. all local variables are declared at the beginning of `main` on contiguous
   lines, and global variables are declared before `main` on contiguous lines.
   Finding errors in the code is not required: the variable check can stop
   where the block of declarations ends;
4. the data types used in variable declarations are correct;
5. all `#include` directives are at the beginning of the `.c` file (and,
   for nested includes, at the beginning of the `.h` files).

## Specification

### 1. Input

The program accepts three options:

| Option            | Meaning                                   |
| ----------------- | ----------------------------------------- |
| `-i`, `--in`      | input file                                |
| `-o`, `--out`     | output file                               |
| `-v`, `--verbose` | print (or not) the processing statistics  |

The input file is mandatory. It can be given as a plain argument or as the
argument of `-i`/`--in`:

```sh
myPreCompiler input_file.c          # output on stdout
myPreCompiler -i input_file.c       # -o/--out may be used
myPreCompiler --in=input_file.c
```

### 2. Output

Two output modes must be supported:

- with `-o`/`--out`, the processed code is written to the given file;
- without `-o`, the processed code is written to stdout.

```sh
myPreCompiler -i input_file.c -o output_file   # code written to output_file
myPreCompiler -i input_file.c                  # code written to stdout
myPreCompiler input_file.c                     # code written to stdout
myPreCompiler -i input_file.c > output_file    # stdout redirected to a file
```

### Processing statistics

When `-v`/`--verbose` is given, the program must also report:

- the number of variables checked;
- the number of errors found, i.e. variables whose name does not follow the
  rules for a valid identifier;
- for each error, the file and line number where it was found;
- the number of comment lines removed;
- the number of included files;
- size in bytes and number of lines of the input file (before processing);
- size in bytes and number of lines of each included file (before
  processing);
- size in bytes and number of lines of the output (after processing).

```sh
myPreCompiler -v -i input_file.c -o output_file   # prints the statistics
myPreCompiler -i input_file.c -o output_file      # does not
```

*Optional:* print the statistics on standard error instead of standard
output, so that the processed code and the statistics can be redirected to
two different files when the output goes to stdout.

### 3. Errors

The application must handle the errors that may occur at run time:

- invalid command-line options or arguments;
- failure to open the input file or a file named by an `#include`;
- failure to close a file;
- failure to read a file (e.g. empty or corrupted file);
- failure to write a file.

### 4. Program structure and memory usage

- The program must not be monolithic: it must consist of a `main` and several
  functions implementing the main and supporting features.
- The program must be split into at least three files: one with `main`, at
  least one with the functions and at least one header file.
- Dynamic memory allocation should be preferred when choosing data
  structures.
- The code must compile from the command line with `gcc`.

### 5. Testing

The program must be tested with:

- a set of files provided by the instructor;
- a test case written by the members of the group.
