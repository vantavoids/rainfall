#include <stdio.h>
#include <stdlib.h>

int	m;

void	v(void)
{
	char	buf[520];

	fgets(buf, 512, stdin);
	printf(buf);	/* buf IS the format string: the user picks the conversions */
	if (m == 64)
	{
		fwrite("Wait what?!\n", 1, 12, stdout);
		system("/bin/sh");
	}
}

int	main(void)
{
	v();
	return (0);
}
