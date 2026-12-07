#include "sol.h"
#include <stdio.h>

// this example works entirely in C99.

int main(void) {
		sol_value *root;
		sol_error err = {0};

		sol_bool success = sol_parse("{Hello 123}", &root, &err);

		if (!success) {
				sol_print_error(err);
				sol_free_error(&err);
				return 1;
		}

		if (sol_value_is(root, SOL_OBJECT)) {
				sol_object *r_obj = sol_value_get_obj(root, NULL); // too lazy to error handle this properly

				sol_value *hello = sol_object_get(r_obj, "Hello");
				if (sol_value_is(hello, SOL_INTEGER)) {
						printf("Success! root->Hello = %lld\n", sol_value_get_int(hello, NULL));
				}
		}
}
