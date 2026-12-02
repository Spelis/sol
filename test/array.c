#include "sol.h"
#include <stdbool.h>
#include <stdio.h>

int main(void) {
		sol_value *v = sol_new_value(sol_array *, "ifcb", 12, 3.14, 'a', false);
		sol_array *a = sol_get_value(sol_array *, v, NULL);

		sol_set_value(int, sol_array_get(a, 0), 13);

		if (!sol_value_is(sol_array_get(a, 0), SOL_INTEGER))
				return 1;
		if (!sol_value_is(sol_array_get(a, 1), SOL_FLOAT))
				return 1;
		if (!sol_value_is(sol_array_get(a, 2), SOL_CHARACTER))
				return 1;
		if (!sol_value_is(sol_array_get(a, 3), SOL_BOOL))
				return 1;

		sol_int i = sol_get_value(sol_int, sol_array_get(a, 0), NULL);
		sol_float f = sol_get_value(sol_float, sol_array_get(a, 1), NULL);
		sol_char c = sol_get_value(sol_char, sol_array_get(a, 2), NULL);
		sol_bool b = sol_get_value(sol_bool, sol_array_get(a, 3), NULL);

		if (i != 13)
				return 1;
		if (f != 3.14)
				return 1;
		if (c != 'a')
				return 1;
		if (b != false)
				return 1;

		sol_free(v);
}
