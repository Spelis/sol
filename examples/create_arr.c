#include "sol.h"
#include <stdio.h>

int main(void) {
		sol_value *v = sol_new_value(sol_array *, "iiiiiiiii", 12, 23, 34, 45, 56, 67, 78, 89, 90);

		sol_array *a = sol_get_value(sol_array *, v, NULL);

		sol_set_value(int, sol_array_get(a, 3), 2026);

		sol_array_del(a, 5);

		for (size_t i = 0; i < sol_array_size(a); i++) {
				sol_value *n = sol_array_get(a, i);

				printf("%lld\n", sol_get_value(int, n, NULL));
		}

		sol_free(v);
}
