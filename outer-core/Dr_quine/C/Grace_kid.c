#include <stdio.h>

#define	ARG	10, 34, s
#define	STR	"#include <stdio.h>%1$c%1$c#define	ARG	10, 34, s%1$c#define	STR	%2$c%3$s%2$c%1$c#define	BOB	int	main(void) {char *s = STR; printf(s, ARG); return 0;}%1$c%1$cBOB%1$c"
#define	BOB	int	main(void) {char *s = STR; printf(s, ARG); return 0;}

BOB
