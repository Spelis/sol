#include "sol.h"
#include "sol_internal.h"
#include <stdarg.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

void sol_value_free(sol_value *value) {
	if (!value) return;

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

bool sol_value_copy(sol_value *dst, const sol_value *src) {
	if (!dst || !src) return false;

	if (dst == src) return true;

	*dst = (sol_value){0};
	dst->type = src->type;

	switch (src->type) {
	case SOL_NULL:
		break;

	case SOL_BOOL:
		dst->v.boolean = src->v.boolean;
		break;

	case SOL_INTEGER:
		dst->v.integer = src->v.integer;
		break;

	case SOL_FLOAT:
		dst->v.floating = src->v.floating;
		break;

	case SOL_CHARACTER:
		dst->v.character = src->v.character;
		break;

	case SOL_STRING:
		dst->v.string.length = src->v.string.length;
		dst->v.string.data = malloc(src->v.string.length + 1);

		if (!dst->v.string.data) goto error;

		memcpy(dst->v.string.data, src->v.string.data, src->v.string.length);
		dst->v.string.data[src->v.string.length] = '\0';
		break;

	case SOL_ARRAY:
		if (!src->v.array) break;

		dst->v.array = calloc(1, sizeof(*dst->v.array));
		if (!dst->v.array) goto error;

		if (src->v.array->count) {
			dst->v.array->items = calloc(src->v.array->count, sizeof(*dst->v.array->items));

			if (!dst->v.array->items) goto error;

			dst->v.array->capacity = src->v.array->count;

			for (size_t i = 0; i < src->v.array->count; i++) {
				if (!sol_value_copy(&dst->v.array->items[i], &src->v.array->items[i])) goto error;

				dst->v.array->count++;
			}
		}
		break;

	case SOL_OBJECT:
		if (!src->v.object) break;

		dst->v.object = calloc(1, sizeof(*dst->v.object));
		if (!dst->v.object) goto error;

		if (src->v.object->count) {
			dst->v.object->items = calloc(src->v.object->count, sizeof(*dst->v.object->items));

			if (!dst->v.object->items) goto error;

			dst->v.object->capacity = src->v.object->count;

			for (size_t i = 0; i < src->v.object->count; i++) {
				sol_entry *src_entry = &src->v.object->items[i];
				sol_entry *dst_entry = &dst->v.object->items[i];

				dst_entry->key = sol_strdup(src_entry->key);
				if (!dst_entry->key) goto error;

				if (!sol_value_copy(&dst_entry->value, &src_entry->value)) goto error;

				dst->v.object->count++;
			}
		}
		break;

	default:
		goto error;
	}

	return true;

error:
	sol_value_free(dst);
	return false;
}

void sol_free(sol_value *value) {
	if (!value) return;

	sol_value_free(value);
	free(value);
}

bool sol_escape(char c, char *out) {
	switch (c) {
	case '0':
		*out = '\0';
		break;
	case 'a':
		*out = '\a';
		break;
	case 'b':
		*out = '\b';
		break;
	case 'f':
		*out = '\f';
		break;
	case 'n':
		*out = '\n';
		break;
	case 'r':
		*out = '\r';
		break;
	case 't':
		*out = '\t';
		break;
	case 'v':
		*out = '\v';
		break;
	case '\\':
		*out = '\\';
		break;
	case '\'':
		*out = '\'';
		break;
	case '"':
		*out = '"';
		break;
	default:
		return false;
	}

	return true;
}

const char *sol_entry_key(const sol_entry *entry) {
	return entry->key;
}

const sol_value *sol_entry_value(const sol_entry *entry) {
	return &entry->value;
}

sol_type sol_value_type(const sol_value *v) {
	return v->type;
}

char *sol_format_text(const char *fmt, ...) {
	va_list args;
	va_start(args, fmt);

	va_list copy;
	va_copy(copy, args);
	int length = vsnprintf(NULL, 0, fmt, copy);
	va_end(copy);

	if (length < 0) {
		va_end(args);
		return NULL;
	}

	char *buffer = malloc((size_t)length + 1);

	if (!buffer) {
		va_end(args);
		return NULL;
	}

	vsnprintf(buffer, (size_t)length + 1, fmt, args);
	va_end(args);

	return buffer;
}

void sol_print_error(const sol_error e) {
	fprintf(stderr, "\x1b[31m%s\x1b[0m\n", e.message);
}

void sol_free_error(sol_error e) {
	free(e.message);
}

void sol_set_error(sol_error *error, sol_error_type type, char *message) {
	if (!error || error->message) {
		free(message);
		return;
	}

	*error = (sol_error){
	  .type = type,
	  .message = message,
	};
}

uint64_t sol_hash(const char *str) {
	uint64_t hash = 14695981039346656037ULL;

	while (*str) {
		hash ^= (unsigned char)*str++;
		hash *= 1099511628211ULL;
	}

	return hash;
}

static size_t sol_string_memory_usage(const sol_string *str) {
	if (!str) return 0;

	return sizeof(*str) + str->length + 1;
}

static size_t sol_array_memory_usage(const sol_array *array) {
	if (!array) return 0;

	size_t total = sizeof(*array);
	total += array->capacity * sizeof(*array->items);

	for (size_t i = 0; i < array->count; i++)
		total += sol_value_memory_usage(&array->items[i]);

	return total;
}

static size_t sol_object_memory_usage(const sol_object *object) {
	if (!object) return 0;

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
	if (!value) return 0;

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

char *sol_strdup(const char *str) {
	size_t len = strlen(str) + 1;
	char *copy = malloc(len);

	if (copy) memcpy(copy, str, len);

	return copy;
}
