#include <sol.h>
#include <stdbool.h>
#include <string.h>

int main(void) {
		const char source[] = "{Hello \"World!\"}";

		sol_value *v;
		sol_error *e = NULL;
		bool success = sol_parse(source, &v, e);

		if (!success && e) {
				sol_print_error(*e);
				sol_free_error(*e);
				return 1;
		}
		e = NULL;

		sol_set_value(char *,                                              // type
		              sol_object_get(sol_get_value(sol_object *, v, NULL), // get the object
		                             "Hello"),                             // sol_value* to set
		              "SOL!"                                               // string value
		);

		if (sol_value_is(v, SOL_OBJECT)) {
				sol_object *obj = sol_get_value(sol_object *, v, NULL);

				sol_value *ent = sol_object_get(obj, "Hello");

				if (sol_value_is(ent, SOL_STRING)) {
						sol_string s = sol_get_value(char *, ent, NULL);

						if (strcmp("SOL!", s.data) == 0)
								return 0;
						else
								return 1;
				}
		} else
				return 1;

		sol_free(v);
		return 0;
}
