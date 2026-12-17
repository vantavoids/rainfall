#include <stdio.h>
#include <string.h>
#include <unistd.h>

char	*p(char *dst, char *prompt)
{
	char	buffer[4096];

	puts(prompt);
	read(0, buffer, sizeof(buffer));
	*strchr(buffer, '\n') = 0;
	return strncpy(dst, buffer, 20);
}

void	pp(char *dst)
{
	char	a[20];
	char	b[20];

	p(a, " - ");
	p(b, " - ");
	strcpy(dst, a);
	strcat(dst, " ");
	strcat(dst, b);
}

int	main(void)
{
	char	dst[42];

	pp(dst);
	return puts(dst);
}
