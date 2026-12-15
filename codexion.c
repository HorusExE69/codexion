#include "codexion.h"

int	main(int ac, char **av)
{
	t_data	*res;

	res = parser(ac, av);
	if (!res)
	{
		__builtin_printf("Error: invalid arguments\n");
		return (1);
	}
	__builtin_printf("=== Codexion arguments ===\n");
	__builtin_printf("number_of_coders     : %d\n", res->nb_coders);
	__builtin_printf("time_to_burnout      : %d ms\n", res->tt_burnout);
	__builtin_printf("time_to_compile      : %d ms\n", res->tt_compil);
	__builtin_printf("time_to_debug        : %d ms\n", res->tt_debug);
	__builtin_printf("time_to_refactor     : %d ms\n", res->tt_refactor);
	__builtin_printf("nb_compiles_required : %d\n", res->nb_compil);
	__builtin_printf("dongle_cooldown      : %d ms\n", res->dgl_cntdwn);
	if (res->scheduler == FIFO)
		__builtin_printf("scheduler            : fifo\n");
	else if (res->scheduler == EDF)
		__builtin_printf("scheduler            : edf\n");
	else
		__builtin_printf("scheduler            : INVALID\n");
	__builtin_printf("==========================\n");
	return (0);
}