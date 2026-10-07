#include <stdio.h>
#include <stdlib.h>

int	m;

void	p(char *s)
{
	printf(s);	/* prints the caller's string as a format: same bug, one call deeper */
}

void	n(void)
{
	char	buf[520];

	fgets(buf, 512, stdin);
	p(buf);
	if (m == 0x1025544)	/* 16930116: a number you'll be printing the hard way */
	{
		system("/bin/sh");
	}
}

int	main(void)
{
	n();
	return (0);
}
