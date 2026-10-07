#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int	main(int ac, char **av)
{
	int	effective_gid;
	int	effective_uid;

	(void)ac;
	if (atoi(av[1]) == 423)
	{
		effective_gid = getegid();
		effective_uid = geteuid();
		setresgid(effective_gid, effective_gid, effective_gid);
		setresuid(effective_uid, effective_uid, effective_uid);
		execve("/bin/sh", (char *[]){"/bin/sh", NULL}, NULL);
	}
	else
		fwrite("No !\n", 1, 5, stderr);
	return (0);
}
