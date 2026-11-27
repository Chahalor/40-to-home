#include <stdio.h>
#define BOB	10, 34, s

char	*send_programm(void)
{
	char	*src = "#include <stdio.h>%1$c#define BOB	10, 34, s%1$c%1$cchar	*send_programm(void)%1$c{%1$c	char	*src = %2$c%3$s%2$c;%1$c	return src;%1$c}%1$c%1$c// comment outside (nice main bro)%1$cint	main(void)%1$c{%1$c	// comment inside (thx, it was a lot of work)%1$c	char *s = send_programm();%1$c	printf(s, BOB);%1$c}%1$c";
	return src;
}

// comment outside (nice main bro)
int	main(void)
{
	// comment inside (thx, it was a lot of work)
	char *s = send_programm();
	printf(s, BOB);
}
