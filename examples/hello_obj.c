#include "sol.h"
#include <stdio.h>

int main(void) {
		const char source[] = "{Hello \"World!\"}";

		sol_value *v;
		sol_error *e = NULL;
		sol_bool success = sol_parse(source, &v, e);

		if (!success && e) {
				sol_print_error(*e);
				sol_free_error(*e);
				return 1;
		}
		e = NULL;

		sol_set_value(char *, sol_object_get(sol_get_value(sol_object *, v, NULL), "Hello"), "SOL!");

		if (sol_value_is(v, SOL_OBJECT)) {
				sol_object *obj = sol_get_value(sol_object *, v, NULL);

				sol_value *ent = sol_object_get(obj, "Hello");

				if (sol_value_is(ent, SOL_STRING)) {
						sol_string s = sol_get_value(char *, ent, NULL);
						printf("Hello, %.*s\n", (int)s.length, s.data);
				}
		}

		printf("mem: %zu bytes\n", sol_value_memory_usage(v));

		sol_free(v);
		return 0;
}
