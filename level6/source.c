#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* never called; cats the next pass straight to stdout */
void	n(void)
{
	system("/bin/cat /home/user/level7/.pass");
}

void	m(void)
{
	puts("Nope");
}

int	main(int ac, char **av)
{
	char	*buf;
	void	(**fp)(void);

	(void)ac;
	buf = malloc(64);
	fp = malloc(4);
	*fp = m;
	strcpy(buf, av[1]);	/* 64-byte buffer, no bounds check: overflows into fp */
	(*fp)();
	return (0);
}
