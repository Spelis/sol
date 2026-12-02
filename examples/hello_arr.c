#include "sol.h"
#include <stdio.h>

int main(void) {
		// ["Hello" ", " "World", '! '\n]
		const char source[] = "[\"Hello\" \", \" \"World\", '! '\\n]";

		sol_value *v;
		sol_error *e = NULL;
		sol_bool success = sol_parse(source, &v, e);

		if (!success) {
				sol_print_error(*e);
				sol_free_error(*e);
				return 1;
		}

		if (sol_value_type(v) == SOL_ARRAY) {
				sol_array *arr = sol_get_value(sol_array *, v, NULL);

				sol_array_set(arr, 2, sol_new_value(char *, "SOL"));

				for (size_t i = 0; i < sol_array_size(arr); i++) {
						const sol_value *val = sol_array_get(arr, i);

						if (sol_value_type(val) == SOL_STRING) {
								sol_string s = sol_get_value(char *, val, NULL);
								printf("%.*s", (int)s.length, s.data);
						} else if (sol_value_type(val) == SOL_CHARACTER) {
								printf("%c", sol_get_value(char, val, NULL));
						}
				}
		}

		printf("mem: %zu bytes\n", sol_value_memory_usage(v));

		sol_free(v);
		return 0;
}
