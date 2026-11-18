#include "types.h"
#include "value.h"
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

bool sol_array_append(sol_array *array, const sol_value *value) {
		if (!array || !value)
				return false;

		sol_value copy = {0};

		if (!sol_value_copy(&copy, value))
				return false;

		if (array->count == array->capacity) {
				size_t capacity = array->capacity ? array->capacity * 2 : 8;

				sol_value *items = realloc(array->items, capacity * sizeof(*items));

				if (!items) {
						sol_value_free(&copy);
						return false;
				}

				array->items = items;
				array->capacity = capacity;
		}

		array->items[array->count++] = copy;
		return true;
}

size_t sol_array_size(const sol_array *array) {
		return array ? array->count : 0;
}

sol_value *sol_array_get(const sol_array *array, size_t index) {
		if (!array || index >= array->count)
				return NULL;

		return &array->items[index];
}

bool sol_array_set(sol_array *array, size_t idx, const sol_value *value) {
		if (!array || idx >= array->count)
				return false;

		sol_value_free(&array->items[idx]);

		array->items[idx] = *value;

		return true;
}

bool sol_array_del(sol_array *array, size_t idx) {
		if (!array || idx >= array->count)
				return false;

		sol_value_free(&array->items[idx]);

		memmove(&array->items[idx], &array->items[idx + 1],
		        (array->count - idx - 1) * sizeof(sol_value));
		array->count--;

		return true;
}
