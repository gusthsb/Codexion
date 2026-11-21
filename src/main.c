#include "codexion.h"

int	main(int argc, char **argv)
{
	t_config	cfg;
	t_sim		sim;

	if (parse_args(argc, argv, &cfg) != 0)
		return (1);
	if (init_sim(&sim, &cfg) != 0)
		return (1);
	cleanup_sim(&sim);
	return (0);
}
