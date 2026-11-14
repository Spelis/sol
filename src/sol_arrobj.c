#include "sol_internal.h"
#include <stdlib.h>
#include <string.h>

static sol_entry *sol_object_find(sol_object *object, const char *key) {
	if (!object || !key || !object->table_capacity) return NULL;

	uint64_t hash = sol_hash(key);
	size_t index = hash % object->table_capacity;

	while (object->table[index].index != SOL_HASH_EMPTY) {
		sol_hash_entry *entry = &object->table[index];

		if (entry->hash == hash && strcmp(object->items[entry->index].key, key) == 0)
			return &object->items[entry->index];

		index = (index + 1) % object->table_capacity;
	}

	return NULL;
}

static bool sol_object_rehash(sol_object *object, size_t capacity) {
	sol_hash_entry *table = calloc(capacity, sizeof(*table));
	if (!table) return false;

	for (size_t i = 0; i < object->count; i++) {
		uint64_t hash = sol_hash(object->items[i].key);
		size_t slot = hash & (capacity - 1);

		while (table[slot].index != SOL_HASH_EMPTY)
			slot = (slot + 1) & (capacity - 1);

		table[slot] = (sol_hash_entry){
		  .hash = hash,
		  .index = i,
		};
	}

	free(object->table);
	object->table = table;
	object->table_capacity = capacity;

	return true;
}

static bool sol_object_hash_init(sol_object *object) {
	if (object->table_capacity) return true;

	return sol_object_rehash(object, 8);
}

static bool sol_object_hash_insert(sol_object *object, size_t index) {
	if (!object->table_capacity && !sol_object_hash_init(object)) return false;

	if ((object->count * 4) >= (object->table_capacity * 3)) {
		if (!sol_object_rehash(object, object->table_capacity * 2)) return false;
	}

	uint64_t hash = sol_hash(object->items[index].key);
	size_t slot = hash & (object->table_capacity - 1);

	while (object->table[slot].index != SOL_HASH_EMPTY)
		slot = (slot + 1) & (object->table_capacity - 1);

	object->table[slot] = (sol_hash_entry){
	  .hash = hash,
	  .index = index,
	};

	return true;
}

static bool sol_object_hash_remove(sol_object *object, size_t index) {
	(void)index;
	return sol_object_rehash(object, object->table_capacity);
}

bool sol_array_append(sol_array *array, const sol_value *value) {
	if (!array || !value) return false;

	sol_value copy = {0};

	if (!sol_value_copy(&copy, value)) return false;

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

bool sol_object_append(sol_object *object, char *key, sol_value value) {
	if (!object || !key) return false;

	if (object->count == object->capacity) {
		size_t capacity = object->capacity ? object->capacity * 2 : 8;

		sol_entry *items = realloc(object->items, capacity * sizeof(*items));
		if (!items) return false;

		object->items = items;
		object->capacity = capacity;
	}

	size_t index = object->count;

	object->items[index] = (sol_entry){
	  .key = key,
	  .value = value,
	};

	object->count++;

	if (!sol_object_hash_insert(object, index)) {
		object->count--;
		return false;
	}

	return true;
}

bool sol_object_set(sol_object *object, const char *key, sol_value *value) {
	if (!object || !key || !value) return false;

	sol_entry *entry = sol_object_find(object, key);

	if (entry) {
		sol_value_free(&entry->value);
		entry->value = *value;
		*value = (sol_value){0};
		return true;
	}

	char *key_copy = sol_strdup(key);
	if (!key_copy) return false;

	if (object->count == object->capacity) {
		size_t capacity = object->capacity ? object->capacity * 2 : 8;

		sol_entry *items = realloc(object->items, capacity * sizeof(*items));

		if (!items) {
			free(key_copy);
			return false;
		}

		object->items = items;
		object->capacity = capacity;
	}

	size_t index = object->count;

	object->items[index] = (sol_entry){
	  .key = key_copy,
	  .value = *value,
	};

	object->count++;

	if (!sol_object_hash_insert(object, index)) {
		object->count--;
		free(key_copy);
		return false;
	}

	*value = (sol_value){0};
	return true;
}

size_t sol_array_size(const sol_array *array) {
	return array ? array->count : 0;
}

sol_value *sol_array_get(const sol_array *array, size_t index) {
	if (!array || index >= array->count) return NULL;

	return &array->items[index];
}

bool sol_array_set(sol_array *array, size_t idx, const sol_value *value) {
	if (!array || idx >= array->count) return false;

	sol_value_free(&array->items[idx]);

	array->items[idx] = *value;

	return true;
}

size_t sol_object_size(const sol_object *object) {
	return object ? object->count : 0;
}

sol_value *sol_object_get(const sol_object *object, const char *key) {
	sol_entry *entry = sol_object_find((sol_object *)object, key);
	return entry ? &entry->value : NULL;
}

sol_entry *sol_object_geti(const sol_object *object, size_t index) {
	if (!object || index >= object->count) return NULL;

	return &object->items[index];
}

bool sol_object_deli(sol_object *object, size_t index) {
	if (!object || index >= object->count) return false;

	sol_entry e = object->items[index];

	sol_value_free(&e.value);
	free(e.key);

	memmove(&object->items[index], &object->items[index + 1],
	        (object->count - index - 1) * sizeof(*object->items));

	object->count--;

	if (object->table_capacity) return sol_object_hash_remove(object, index);

	return true;
}

bool sol_object_del(sol_object *object, const char *key) {
	if (!object || !key) return false;

	for (size_t i = 0; i < object->count; i++) {
		if (strcmp(object->items[i].key, key) == 0) return sol_object_deli(object, i);
	}

	return false;
}

bool sol_array_del(sol_array *array, size_t idx) {
	if (!array || idx >= array->count) return false;

	sol_value_free(&array->items[idx]);

	memmove(&array->items[idx], &array->items[idx + 1], (array->count - idx - 1) * sizeof(sol_value));
	array->count--;

	return true;
}

bool sol_object_haskey(sol_object *object, const char *key) {
	if (!object || !key || !value) return false;

	sol_entry *entry = sol_object_find(object, key);

	if (entry) {
		return true;
	}
}
