#include <stdio.h>
#define STR "#include <stdio.h>%1$c#define STR %2$c%3$s%2$c%1$c#define BOB 10, 34, STR, s%1$c#define RUN(...) int main(void) { const char *s = #__VA_ARGS__; __VA_ARGS__ }%1$cRUN(%4$s)%1$c"
#define BOB 10, 34, STR, s
#define RUN(...) int main(void) { const char *s = #__VA_ARGS__; __VA_ARGS__ }
RUN(printf(STR, BOB);)
