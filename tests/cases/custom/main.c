#include "types.h" // should trigger the include branch
//#include "missing.h"  // uncomment to test the include error
#include "nested.h"
// Single-line comment

/*
   Multi-line comment
   that must not interfere
   with parsing
*/

// Valid declarations
int validVariable;
float _anotherValid123;

// Invalid declarations
int 1invalidVariable;
char has space;       // contains a space
int if;               // "if" is a keyword
double double;        // double error: keyword + redeclaration
int has_underscore ;  // valid: the space before ';' is not part of the name

Student st;


/* String containing comment-like symbols */
char *test;

// Last global variable
int lastVariable;

int main(int argc, char const *argv[])
{
    printf("String with // fake comment\n"); 
    printf("String with /* fake comment */ inside\n");
    printf("String with #include \"fake.h\"\n");

    st.id = has_underscore;
    return 0;
}
