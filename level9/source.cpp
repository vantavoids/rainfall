#include <cstdlib>
#include <cstring>

class	N
{
	int	nb;
	char	*some_str;

public:
	N(int val) : nb(val)
	{
		this->func = &N::operator+;
	}

	int	operator+(N& other)
	{
		return this->nb + other.nb;
	}

	int	operator-(N& other)
	{
		return this->nb - other.nb;
	}

	void setAnnotatation(char *something)
	{
		memcpy(some_str, something, strlen(something));
	}

	int (N::*func)(N &);
};

int	main(int ac, char **av)
{
	N	*a;
	N	*b;

	if (ac < 1)
		exit(1);
	a = new N(5);
	b = new N(6);
	a->setAnnotatation(av[1]);
	return ((b->*(b->func))(*a));
}
