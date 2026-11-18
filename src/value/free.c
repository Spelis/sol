#include "types.h"
#include <stdlib.h>

void sol_value_free(sol_value *value) {
		if (!value)
				return;

		switch (value->type) {
		case SOL_STRING:
				free(value->v.string.data);
				break;

		case SOL_ARRAY:
				if (value->v.array) {
						for (size_t i = 0; i < value->v.array->count; i++)
								sol_value_free(&value->v.array->items[i]);

						free(value->v.array->items);
						free(value->v.array);
				}
				break;

		case SOL_OBJECT:
				if (value->v.object) {
						for (size_t i = 0; i < value->v.object->count; i++) {
								free(value->v.object->items[i].key);
								sol_value_free(&value->v.object->items[i].value);
						}

						free(value->v.object->items);
						free(value->v.object->table);
						free(value->v.object);
				}
				break;

		default:
				break;
		}

		*value = (sol_value){0};
}

void sol_free(sol_value *value) {
		if (!value)
				return;

		sol_value_free(value);
		free(value);
}
