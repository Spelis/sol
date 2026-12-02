#include "types.h"
#include "value.h"
#include "sol.h"
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

sol_value *sol_value_new_null(void) {
		sol_value *v = malloc(sizeof(sol_value));
		v->type = SOL_NULL;
		return v;
}

sol_value *sol_value_new_int(sol_int value) {
		sol_value *v = malloc(sizeof(sol_value));
		v->type = SOL_INTEGER;
		v->v.integer = value;
		return v;
}

sol_value *sol_value_new_float(sol_float value) {
		sol_value *v = malloc(sizeof(sol_value));
		v->type = SOL_FLOAT;
		v->v.floating = value;
		return v;
}

sol_value *sol_value_new_str(const char *value) {
		if (!value)
				return NULL;

		sol_value *v = malloc(sizeof(*v));
		if (!v)
				return NULL;

		v->type = SOL_STRING;
		v->v.string.length = strlen(value);
		v->v.string.data = malloc(v->v.string.length + 1);

		strcpy(v->v.string.data, value);

		return v;
}

sol_value *sol_value_new_char(sol_char value) {
		sol_value *v = malloc(sizeof(sol_value));
		v->type = SOL_CHARACTER;
		v->v.character = value;
		return v;
}

sol_value *sol_value_new_bool(sol_bool value) {
		sol_value *v = malloc(sizeof(sol_value));
		v->type = SOL_BOOL;
		v->v.boolean = value;
		return v;
}

static sol_type _sol_value_get_type(char c) {
		switch (c) {
		case 'n':
				return SOL_NULL;
		case 'b':
				return SOL_BOOL;
		case 'i':
				return SOL_INTEGER;
		case 'f':
				return SOL_FLOAT;
		case 's':
				return SOL_STRING;
		case 'c':
				return SOL_CHARACTER;
		case 'a':
				return SOL_ARRAY;
		case 'o':
				return SOL_OBJECT;
		}
		return SOL_NULL;
}

sol_value *sol_value_new_arr(const char *types, ...) {
		if (!types)
				return NULL;

		sol_array *a = calloc(1, sizeof(*a));
		if (!a)
				return NULL;

		sol_value *v = malloc(sizeof(*v));
		if (!v) {
				free(a);
				return NULL;
		}

		va_list args;
		va_start(args, types);

		for (const char *p = types; *p; p++) {
				sol_value *item = NULL;
				sol_bool owned = false;

				switch (_sol_value_get_type(*p)) {
				case SOL_NULL:
						if (*p != 'n')
								goto error;
						item = sol_value_new_null();
						owned = true;
						break;

				case SOL_BOOL:
						item = sol_value_new_bool(va_arg(args, int));
						owned = true;
						break;

				case SOL_INTEGER:
						item = sol_value_new_int(va_arg(args, long long));
						owned = true;
						break;

				case SOL_FLOAT:
						item = sol_value_new_float(va_arg(args, double));
						owned = true;
						break;

				case SOL_STRING:
						item = sol_value_new_str(va_arg(args, const char *));
						owned = true;
						break;

				case SOL_CHARACTER:
						item = sol_value_new_char(va_arg(args, int));
						owned = true;
						break;

				case SOL_ARRAY:
				case SOL_OBJECT:
						item = va_arg(args, sol_value *);
						owned = false;
						break;

				default:
						goto error;
				}

				if (!item || !sol_array_append(a, item)) {
						sol_free(item);
						goto error;
				}

				if (owned)
						sol_free(item);
		}

		va_end(args);

		v->type = SOL_ARRAY;
		v->v.array = a;

		return v;

error:
		va_end(args);
		sol_value temporary = {
		    .type = SOL_ARRAY,
		    .v.array = a,
		};

		sol_value_free(&temporary);
		return NULL;
}

sol_value *sol_value_new_obj(const char *types, ...) {
		if (!types)
				return NULL;

		sol_object *o = calloc(1, sizeof(*o));
		if (!o)
				return NULL;

		sol_value *v = calloc(1, sizeof(*v));
		if (!v) {
				free(o);
				return NULL;
		}

		va_list args;
		va_start(args, types);

		sol_bool owned = false;

		for (const char *p = types; *p; p++) {
				const char *key = va_arg(args, const char *);
				sol_value *item = NULL;

				switch (_sol_value_get_type(*p)) {
				case SOL_NULL:
						if (*p != 'n')
								goto error;
						item = sol_value_new_null();
						owned = true;
						break;

				case SOL_BOOL:
						item = sol_value_new_bool(va_arg(args, int));
						owned = true;
						break;

				case SOL_INTEGER:
						item = sol_value_new_int(va_arg(args, int));
						owned = true;
						break;

				case SOL_FLOAT:
						item = sol_value_new_float(va_arg(args, double));
						owned = true;
						break;

				case SOL_STRING:
						item = sol_value_new_str(va_arg(args, const char *));
						owned = true;
						break;

				case SOL_CHARACTER:
						item = sol_value_new_char(va_arg(args, int));
						owned = true;
						break;

				case SOL_ARRAY:
				case SOL_OBJECT:
						item = va_arg(args, sol_value *);
						owned = false;
						break;
				}

				if (!key || !item || !sol_object_set(o, key, item)) {
						if (owned)
								sol_free(item);
						goto error;
				}

				if (owned)
						sol_free(item);
		}

		va_end(args);

		v->type = SOL_OBJECT;
		v->v.object = o;
		return v;

error:
		{
				va_end(args);

				sol_value temporary = {
				    .type = SOL_OBJECT,
				    .v.object = o,
				};

				sol_value_free(&temporary);
				free(v);
				return NULL;
		}
}
