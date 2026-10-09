#include <cstring>
#include <unistd.h>

class	N
{
	char	annotation[100];
	int	number;

public:
	N(int n)
	{
		this->number = n;
	}

	void	setAnnotation(char *str)
	{
		memcpy(this->annotation, str, strlen(str));
	}

	virtual int	operator+(N &other)
	{
		return this->number + other.number;
	}

	virtual int	operator-(N &other)
	{
		return this->number - other.number;
	}
};

int	main(int argc, char **argv)
{
	N	*a;
	N	*b;

	if (argc < 2)
		_exit(1);
	a = new N(5);
	b = new N(6);
	a->setAnnotation(argv[1]);
	return ((*b) + (*a));
}
