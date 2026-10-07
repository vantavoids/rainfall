#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/* never called from main; the shell they built and walled off */
void	o(void)
{
	system("/bin/sh");
	_exit(1);
}

void	n(void)
{
	char	buf[520];

	fgets(buf, 512, stdin);
	printf(buf);	/* format string bug, same as ever */
	exit(1);	/* the call we hijack: exit@got gets repointed at o() */
}

int	main(void)
{
	n();
	return (0);
}
