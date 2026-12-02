#include "sol.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
		sol_value *arr = sol_new_value(sol_array *, "s", "Hello, World!");
		sol_value *obj = sol_new_value(sol_object *, "s", "hello", "Hello, World!");

		sol_value *v = sol_new_value(sol_object *, "sifbao", "name", "Spelis", "age", 16, "height",
		                             1.74, "alive", true, "yo", arr, "hi", obj);

		sol_value *hi = sol_new_value(char *, "HIIII!!!");
		sol_object_set(sol_get_value(sol_object *, v, NULL), "age", hi);

		sol_object_del(sol_get_value(sol_object *, v, NULL), "height");

		sol_free(hi);
		sol_free(arr);
		sol_free(obj);

		if (!v) {
				free(v);
				return 1;
		}

		// alternatively use sol_format.h

		sol_object *o = sol_get_value(sol_object *, v, NULL);
		for (size_t i = 0; i < sol_object_size(o); i++) {
				sol_entry *e = sol_object_geti(o, i);

				const sol_value *n = sol_entry_value(e);
				sol_type t = sol_value_type(n);

				sol_string s;

				switch (t) {
				case SOL_NULL:
						printf("%s : NULL\n", sol_entry_key(e));
						break;
				case SOL_BOOL:
						printf("%s : %s\n", sol_entry_key(e),
						       sol_get_value(sol_bool, n, NULL) ? "true" : "false");
						break;
				case SOL_INTEGER:
						printf("%s : %lld\n", sol_entry_key(e), sol_get_value(int, n, NULL));
						break;
				case SOL_FLOAT:
						printf("%s : %f\n", sol_entry_key(e), sol_get_value(float, n, NULL));
						break;
				case SOL_STRING:
						s = sol_get_value(sol_string, n, NULL);
						printf("%s : \"%.*s\"\n", sol_entry_key(e), (int)s.length, s.data);
						break;
				case SOL_CHARACTER:
						printf("%s : %c\n", sol_entry_key(e), sol_get_value(char, n, NULL));
						break;
				case SOL_ARRAY:
						printf("%s : [...]\n", sol_entry_key(e));
						break;
				case SOL_OBJECT:
						printf("%s : {...}\n", sol_entry_key(e));
						break;
				}
		}

		printf("mem: %zu bytes\n", sol_value_memory_usage(v));

		sol_free(v);
		return 0;
}
