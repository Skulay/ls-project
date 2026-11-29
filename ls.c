#include "ls.h"

int main(int ac, char **av)
{
	t_opts	opts;
	int		first;

	opts = new_opts();
	first = parse_opts(ac, av, &opts); // return 1 si pas d'option ou 1 option
	if (first == ac)
		// fonction ls classique, lister "." avec opts
	else
		// le reste avec argument
	return (0);
}