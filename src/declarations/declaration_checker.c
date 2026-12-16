#include "declaration_checker.h"

#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "utils/utils.h"

/*
 * Regular expressions (POSIX extended syntax).
 *
 * Note: without REG_NEWLINE, '.' and negated bracket expressions also match
 * '\n', which lets TYPEDEF_STRUCT_RE recognize definitions spanning
 * several lines when it is applied to the rest of the file.
 */

/* A declaration: one or more type keywords, then the declared name(s).
 * User-defined types are inserted between HEAD and TAIL. Capture groups:
 * 1-3 = type prefix, 4 = declared name(s). */
#define DECLARATION_RE_HEAD                                                       \
    "[[:space:]]*(((typedef|register|volatile|void|_Bool|complex|_Complex|auto|" \
    "const|static|struct|unsigned|long|short|int|float|char|double|[[:alnum:]_]+_t"
#define DECLARATION_RE_TAIL ")*)*[ *])*([^;[()]*[^ ();[])"
#define DECLARATION_NAME_GROUP 4

/* typedef <type> <name>;  ->  group 1 = name */
#define TYPEDEF_RE "^[ \t]*typedef[[:space:]]+[[:alnum:]_]+[[:space:]]+\\**(.+);"

/* struct <tag> {  ->  group 2 = tag */
#define STRUCT_RE "^[ \t]*(struct)[[:space:]]*\\**[[:space:]]+(.*[^ ])[[:space:]]*\\{"

/* [typedef] struct [<tag>] { ... } <name>;  ->  group 3 = tag (optional), group 4 = name */
#define TYPEDEF_STRUCT_RE                                                          \
    "^[ \t]*(typedef)*[[:space:]]*(struct)[[:space:]]*\\**[[:space:]]*([^{}]*[^ ])?" \
    "[[:space:]]*\\{[^}]*\\}[[:space:]]*([^{};]*[^ ])[[:space:]]*;"

#define MAX_GROUPS 10

/* Reserved words of the C language (C11 + C23 typeof). */
static const char *const C_KEYWORDS[] = {
    "auto",       "break",     "case",           "char",          "const",
    "continue",   "default",   "do",             "double",        "else",
    "enum",       "extern",    "float",          "for",           "goto",
    "if",         "inline",    "int",            "long",          "register",
    "restrict",   "return",    "short",          "signed",        "sizeof",
    "static",     "struct",    "switch",         "typedef",       "typeof",
    "typeof_unqual", "union",  "unsigned",       "void",          "volatile",
    "while",      "_Alignas",  "_Alignof",       "_Atomic",       "_Bool",
    "_Complex",   "_Generic",  "_Imaginary",     "_Noreturn",     "_Static_assert",
    "_Thread_local",
};

typedef enum {
    NAME_OK,
    NAME_EMPTY,
    NAME_HAS_WHITESPACE,
    NAME_INVALID_CHARACTER,
    NAME_IS_KEYWORD,
    NAME_STARTS_WITH_DIGIT,
} NameStatus;

static const char *name_status_reason(NameStatus status) {
    switch (status) {
    case NAME_EMPTY:             return "empty name";
    case NAME_HAS_WHITESPACE:    return "contains whitespace";
    case NAME_INVALID_CHARACTER: return "contains invalid characters";
    case NAME_IS_KEYWORD:        return "reserved keyword";
    case NAME_STARTS_WITH_DIGIT: return "starts with a digit";
    case NAME_OK:                break;
    }
    return "valid";
}

static bool is_keyword(const char *name) {
    for (size_t i = 0; i < sizeof(C_KEYWORDS) / sizeof(C_KEYWORDS[0]); i++) {
        if (strcmp(name, C_KEYWORDS[i]) == 0) {
            return true;
        }
    }
    return false;
}

/* Applies the C rules for identifiers to @p name. */
static NameStatus validate_name(const char *name) {
    if (name[0] == '\0') {
        return NAME_EMPTY;
    }
    for (const char *c = name; *c != '\0'; c++) {
        if (isspace((unsigned char)*c)) {
            return NAME_HAS_WHITESPACE;
        }
    }
    for (const char *c = name; *c != '\0'; c++) {
        if (!isalnum((unsigned char)*c) && *c != '_') {
            return NAME_INVALID_CHARACTER;
        }
    }
    if (is_keyword(name)) {
        return NAME_IS_KEYWORD;
    }
    if (isdigit((unsigned char)name[0])) {
        return NAME_STARTS_WITH_DIGIT;
    }
    return NAME_OK;
}

/*
 * Reduces a declarator such as "  *count = 0 " to the bare name "count":
 * skips leading whitespace and pointer stars, drops the initializer and
 * trims trailing whitespace. Works in place and returns a pointer into
 * @p declarator.
 */
static char *clean_name(char *declarator) {
    while (*declarator == '*' || isspace((unsigned char)*declarator)) {
        declarator++;
    }

    char *initializer = strchr(declarator, '=');
    if (initializer != NULL) {
        *initializer = '\0';
    }

    size_t length = strlen(declarator);
    while (length > 0 && isspace((unsigned char)declarator[length - 1])) {
        declarator[--length] = '\0';
    }
    return declarator;
}

/*
 * Validates the name in @p declarator. When @p record is true the name is
 * counted in the statistics and, if invalid, reported as an error.
 */
static NameStatus check_name(char *declarator, Statistics *stats, const char *filename,
                             int line_number, bool record) {
    char *name = clean_name(declarator);
    NameStatus status = validate_name(name);

    if (record) {
        stats->checked_variables++;
        if (status != NAME_OK) {
            stats->invalid_variables++;
            statistics_add_error(stats, filename, line_number, name, name_status_reason(status));
        }
    }
    return status;
}

static int count_newlines(const char *text, size_t length) {
    int count = 0;
    for (size_t i = 0; i < length; i++) {
        if (text[i] == '\n') {
            count++;
        }
    }
    return count;
}

/* True if every capture group from 0 to @p last took part in the match. */
static bool groups_matched(const regmatch_t *groups, int last) {
    for (int i = 0; i <= last; i++) {
        if (groups[i].rm_so == -1) {
            return false;
        }
    }
    return true;
}

static void compile_declaration_re(DeclarationChecker *checker) {
    size_t length = strlen(DECLARATION_RE_HEAD) + strlen(checker->user_types) +
                    strlen(DECLARATION_RE_TAIL);
    char *pattern = SAFE_MALLOC(length + 1);

    strcpy(pattern, DECLARATION_RE_HEAD);
    strcat(pattern, checker->user_types);
    strcat(pattern, DECLARATION_RE_TAIL);
    compile_regex(&checker->declaration_re, pattern);
    free(pattern);
}

/* Adds @p type_name (already validated) to the known types. */
static void add_user_type(DeclarationChecker *checker, const char *type_name) {
    /* Skip types that are already known. */
    size_t name_length = strlen(type_name);
    for (const char *p = strstr(checker->user_types, type_name); p != NULL;
         p = strstr(p + 1, type_name)) {
        if (p > checker->user_types && p[-1] == '|' &&
            (p[name_length] == '|' || p[name_length] == '\0')) {
            return;
        }
    }

    size_t old_length = strlen(checker->user_types);
    char *types = SAFE_MALLOC(old_length + 1 + name_length + 1);
    memcpy(types, checker->user_types, old_length);
    types[old_length] = '|';
    memcpy(types + old_length + 1, type_name, name_length + 1);

    free(checker->user_types);
    checker->user_types = types;

    regfree(&checker->declaration_re);
    compile_declaration_re(checker);
}

/*
 * Validates the type name captured by @p group in @p text and, if valid,
 * registers it as a known type.
 */
static void learn_type(DeclarationChecker *checker, const regmatch_t *groups, int group,
                       const char *text, Statistics *stats, const char *filename,
                       int line_number, bool record) {
    if (groups[group].rm_so == -1) {
        return; /* optional group (e.g. anonymous struct tag) */
    }

    size_t start = (size_t)groups[group].rm_so;
    size_t end = (size_t)groups[group].rm_eo;
    char *declarator = SAFE_STRNDUP(text + start, end - start);
    int actual_line = line_number + count_newlines(text, end);

    if (check_name(declarator, stats, filename, actual_line, record) == NAME_OK) {
        add_user_type(checker, clean_name(declarator));
    }
    free(declarator);
}

/* True if @p line begins (after blanks) with the word @p word. */
static bool starts_with_word(const char *line, const char *word) {
    line += strspn(line, " \t");
    size_t length = strlen(word);
    return strncmp(line, word, length) == 0 &&
           (line[length] == '\0' || isspace((unsigned char)line[length]));
}

/* True if the keyword "struct" appears before the first ';' of @p text. */
static bool has_struct_before_semicolon(const char *text) {
    const char *keyword = strstr(text, "struct");
    const char *semicolon = strchr(text, ';');
    return keyword != NULL && (semicolon == NULL || keyword < semicolon);
}

void checker_init(DeclarationChecker *checker) {
    checker->user_types = SAFE_STRDUP("");
    compile_declaration_re(checker);
    compile_regex(&checker->typedef_re, TYPEDEF_RE);
    compile_regex(&checker->struct_re, STRUCT_RE);
    compile_regex(&checker->typedef_struct_re, TYPEDEF_STRUCT_RE);
}

void checker_free(DeclarationChecker *checker) {
    regfree(&checker->declaration_re);
    regfree(&checker->typedef_re);
    regfree(&checker->struct_re);
    regfree(&checker->typedef_struct_re);
    free(checker->user_types);
    checker->user_types = NULL;
}

void checker_learn_types(DeclarationChecker *checker, const char *line, const char *rest_of_file,
                         Statistics *stats, const char *filename, int line_number) {
    regmatch_t groups[MAX_GROUPS];

    bool is_typedef = starts_with_word(line, "typedef") &&
                      regexec(&checker->typedef_re, rest_of_file, MAX_GROUPS, groups, 0) == 0;
    bool is_struct = has_struct_before_semicolon(rest_of_file);

    if (is_typedef && is_struct) {
        /* typedef struct [tag] { ... } Name;  (possibly on several lines) */
        if (regexec(&checker->typedef_struct_re, rest_of_file, MAX_GROUPS, groups, 0) == 0) {
            learn_type(checker, groups, 4, rest_of_file, stats, filename, line_number, true);
            learn_type(checker, groups, 3, rest_of_file, stats, filename, line_number, true);
        }
    } else if (is_typedef) {
        /* typedef int Name;  The name is counted later by checker_check_line(). */
        if (regexec(&checker->typedef_re, line, MAX_GROUPS, groups, 0) == 0) {
            learn_type(checker, groups, 1, line, stats, filename, line_number, false);
        }
    } else if (is_struct) {
        /* struct Tag { */
        if (regexec(&checker->struct_re, line, MAX_GROUPS, groups, 0) == 0) {
            learn_type(checker, groups, 2, line, stats, filename, line_number, true);
        }
    }
}

/* Checks a single statement (the text between two ';'). */
static void check_statement(DeclarationChecker *checker, const char *statement,
                            Statistics *stats, const char *filename, int line_number) {
    size_t length = strlen(statement);
    char *text = SAFE_MALLOC(length + 2);
    memcpy(text, statement, length);
    text[length] = ';';
    text[length + 1] = '\0';

    regmatch_t groups[MAX_GROUPS];
    if (regexec(&checker->declaration_re, text, MAX_GROUPS, groups, 0) == 0 &&
        groups_matched(groups, DECLARATION_NAME_GROUP)) {
        const regmatch_t *names_match = &groups[DECLARATION_NAME_GROUP];
        char *names = SAFE_STRNDUP(text + names_match->rm_so,
                                   (size_t)(names_match->rm_eo - names_match->rm_so));

        /* "int a, *b = 2, c" declares several variables. */
        char *save = NULL;
        for (char *declarator = strtok_r(names, ",", &save); declarator != NULL;
             declarator = strtok_r(NULL, ",", &save)) {
            check_name(declarator, stats, filename, line_number, true);
        }
        free(names);
    }
    free(text);
}

void checker_check_line(DeclarationChecker *checker, const char *line, Statistics *stats,
                        const char *filename, int line_number) {
    if (strchr(line, ';') == NULL) {
        return;
    }

    char *copy = SAFE_STRDUP(line);
    char *save = NULL;
    for (char *statement = strtok_r(copy, ";", &save); statement != NULL;
         statement = strtok_r(NULL, ";", &save)) {
        check_statement(checker, statement, stats, filename, line_number);
    }
    free(copy);
}
