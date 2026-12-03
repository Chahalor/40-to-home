#include <stdio.h>
#define STR "#include <stdio.h>%1$c#define STR %2$c%3$s%2$c%1$c#define BOB 10, 34, STR, s%1$c#define RUN(...) int main(void) { FILE	*f = fopen(%2$cGrace_kid.c%2$c, %2$cw%2$c);if (!f)return (1);const char *s = #__VA_ARGS__; __VA_ARGS__;fclose(f);}%1$c// comment%1$cRUN(%4$s)%1$c"
#define BOB 10, 34, STR, s
#define RUN(...) int main(void) { FILE	*f = fopen("Grace_kid.c", "w");if (!f)return (1);const char *s = #__VA_ARGS__; __VA_ARGS__;fclose(f);}
// comment
RUN(fprintf(f, STR, BOB))
