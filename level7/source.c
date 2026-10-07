#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct s
{
	int	i;
	char	*buf;
};

char	c[68];	/* global at 0x8049960: fgets dumps level8's .pass in here */

/* never called; prints the global that already holds the next pass */
void	m(void)
{
	printf("%s - %d\n", c, time(NULL));
}

int	main(int ac, char **av)
{
	struct s	*a;
	struct s	*b;
	FILE		*f;

	(void)ac;
	a = malloc(sizeof(*a));
	a->i = 1;
	a->buf = malloc(8);
	b = malloc(sizeof(*b));
	b->i = 2;
	b->buf = malloc(8);
	strcpy(a->buf, av[1]);	/* overflows a->buf into b->buf (the next pointer) */
	strcpy(b->buf, av[2]);	/* writes av[2] wherever b->buf now points */
	f = fopen("/home/user/level8/.pass", "r");
	fgets(c, 68, f);
	puts("~~");		/* the call we redirect to m() via puts@got */
	return (0);
}
