#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char	*p(void)
{
	char	buf[76];

	fflush(stdout);
	gets(buf);	/* gets(), the sequel: the lesson from level1 did not take */
	/* bounce any saved return address that lands in 0xb0000000+ (stack AND libc) */
	if (((unsigned int)__builtin_return_address(0) & 0xb0000000) == 0xb0000000)
	{
		printf("(%p)\n", __builtin_return_address(0));
		_exit(1);
	}
	puts(buf);
	return (strdup(buf));	/* gives our bytes a holiday home on the heap: the way out */
}

int	main(void)
{
	p();
	return (0);
}
