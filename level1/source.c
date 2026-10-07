#include <stdio.h>
#include <stdlib.h>

/* unreachable from main. "unreachable" is doing a lot of work here */
void	run(void)
{
	fwrite("Good... Wait what?\n", 1, 19, stdout);
	system("/bin/sh");
}

int	main(void)
{
	char	buf[76];

	gets(buf);	/* the function that wrote half of CVE history */
	return (0);
}
