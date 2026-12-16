/* Regression test: common declaration styles that are valid. */
typedef unsigned long counter_t;
	typedef struct {          /* anonymous struct, tab-indented */
		int x;
		int y;
	} Vector;

int count = 5;                /* spaces around '=' */
int first = 1, second, *third = 0;
char quote = '"';             // quote inside a character literal
char *url = "http://example.com"; /* comment marker inside a string */
counter_t total; Vector origin;

/* Invalid names must still be reported: */
int bad-name = 3, 2fast;

int main(void)
{
    count = first + second;
    return 0;
}
