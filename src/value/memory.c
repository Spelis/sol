#include "types.h"
#include <string.h>

static size_t sol_string_memory_usage(const sol_string *str) {
		if (!str)
				return 0;

		return sizeof(*str) + str->length + 1;
}

static size_t sol_array_memory_usage(const sol_array *array) {
		if (!array)
				return 0;

		size_t total = sizeof(*array);
		total += array->capacity * sizeof(*array->items);

		for (size_t i = 0; i < array->count; i++)
				total += sol_value_memory_usage(&array->items[i]);

		return total;
}

static size_t sol_object_memory_usage(const sol_object *object) {
		if (!object)
				return 0;

		size_t total = sizeof(*object);
		total += object->capacity * sizeof(*object->items);
		total += object->table_capacity * sizeof(*object->table);

		for (size_t i = 0; i < object->count; i++) {
				const sol_entry *entry = &object->items[i];

				total += strlen(entry->key) + 1;
				total += sol_value_memory_usage(&entry->value);
		}

		return total;
}

size_t sol_value_memory_usage(const sol_value *value) {
		if (!value)
				return 0;

		size_t total = sizeof(*value);

		switch (value->type) {
		case SOL_STRING:
				total += sol_string_memory_usage(&value->v.string);
				break;

		case SOL_ARRAY:
				total += sol_array_memory_usage(value->v.array);
				break;

		case SOL_OBJECT:
				total += sol_object_memory_usage(value->v.object);
				break;

		default:
				break;
		}

		return total;
}
