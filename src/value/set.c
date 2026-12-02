#include "sol.h"
#include "value.h"
#include "types.h"
#include <string.h>

void sol_value_set_null(sol_value *v) {
		if (!v)
				return;

		sol_value_free(v);
		v->type = SOL_NULL;
}

void sol_value_set_int(sol_value *v, long long value) {
		if (!v)
				return;

		sol_value_free(v);
		v->type = SOL_INTEGER;
		v->v.integer = value;
}

void sol_value_set_float(sol_value *v, double value) {
		if (!v)
				return;

		sol_value_free(v);
		v->type = SOL_FLOAT;
		v->v.floating = value;
}

bool sol_value_set_str(sol_value *v, const char *value) {
		if (!v || !value)
				return false;

		char *copy = sol_strdup(value);
		if (!copy)
				return false;

		sol_value_free(v);

		v->type = SOL_STRING;
		v->v.string.data = copy;
		v->v.string.length = strlen(copy);

		return true;
}

void sol_value_set_char(sol_value *v, char value) {
		if (!v)
				return;

		sol_value_free(v);
		v->type = SOL_CHARACTER;
		v->v.character = value;
}

void sol_value_set_bool(sol_value *v, sol_bool value) {
		if (!v)
				return;

		sol_value_free(v);
		v->type = SOL_BOOL;
		v->v.boolean = value;
}

void sol_value_set_arr(sol_value *v, sol_array *value) {
		if (!v)
				return;

		sol_value_free(v);
		v->type = SOL_ARRAY;
		v->v.array = value;
}

void sol_value_set_obj(sol_value *v, sol_object *value) {
		if (!v)
				return;

		sol_value_free(v);
		v->type = SOL_OBJECT;
		v->v.object = value;
}
