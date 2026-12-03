#include <stdio.h>
#include <stdlib.h>
#ifndef COUNT
# define COUNT	5
#endif
#define BOB		10, 34, s, COUNT
#define BOBBY	"#include <stdio.h>%1$c#include <stdlib.h>%1$c#ifndef COUNT%1$c# define COUNT	%4$d%1$c#endif%1$c#define BOB		10, 34, s, COUNT%1$c#define BOBBY	%2$c%3$s%2$c%1$c%1$cint main(void)%1$c{%1$c	char	buffer[67];%1$c	char	*s = BOBBY;%1$c	FILE	*f;%1$c%1$c	if (COUNT < 0)%1$c		return (0);%1$c	snprintf(buffer, sizeof(buffer), %2$cSully_%%d.c%2$c, COUNT);%1$c	f = fopen(buffer, %2$cw%2$c);%1$c	if (!f)%1$c		return (1);%1$c	fprintf(f, s, BOB);%1$c	fclose(f);%1$c	snprintf(buffer, sizeof(buffer), %2$cgcc -DCOUNT=%%d Sully_%%d.c -o Sully_%%d && ./Sully_%%d%2$c, COUNT - 1, COUNT, COUNT, COUNT);%1$c	return (system(buffer) != 0);%1$c}%1$c"

int main(void)
{
	char	buffer[67];
	char	*s = BOBBY;
	FILE	*f;

	if (COUNT < 0)
		return (0);
	snprintf(buffer, sizeof(buffer), "Sully_%d.c", COUNT);
	f = fopen(buffer, "w");
	if (!f)
		return (1);
	fprintf(f, s, BOB);
	fclose(f);
	snprintf(buffer, sizeof(buffer), "gcc -DCOUNT=%d Sully_%d.c -o Sully_%d && ./Sully_%d", COUNT - 1, COUNT, COUNT, COUNT);
	return (system(buffer) != 0);
}
