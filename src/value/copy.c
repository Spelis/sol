#include "sol.h"
#include "types.h"
#include "value.h"
#include <stdlib.h>
#include <string.h>

bool sol_value_copy(sol_value *dst, const sol_value *src) {
		if (!dst || !src)
				return false;

		if (dst == src)
				return true;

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

				if (!dst->v.string.data)
						goto error;

				memcpy(dst->v.string.data, src->v.string.data, src->v.string.length);
				dst->v.string.data[src->v.string.length] = '\0';
				break;

		case SOL_ARRAY:
				if (!src->v.array)
						break;

				dst->v.array = calloc(1, sizeof(*dst->v.array));
				if (!dst->v.array)
						goto error;

				if (src->v.array->count) {
						dst->v.array->items = calloc(src->v.array->count, sizeof(*dst->v.array->items));

						if (!dst->v.array->items)
								goto error;

						dst->v.array->capacity = src->v.array->count;

						for (size_t i = 0; i < src->v.array->count; i++) {
								if (!sol_value_copy(&dst->v.array->items[i], &src->v.array->items[i]))
										goto error;

								dst->v.array->count++;
						}
				}
				break;

		case SOL_OBJECT:
				if (!src->v.object)
						break;

				dst->v.object = calloc(1, sizeof(*dst->v.object));
				if (!dst->v.object)
						goto error;

				if (src->v.object->count) {
						dst->v.object->items = calloc(src->v.object->count, sizeof(*dst->v.object->items));

						if (!dst->v.object->items)
								goto error;

						dst->v.object->capacity = src->v.object->count;

						for (size_t i = 0; i < src->v.object->count; i++) {
								sol_entry *src_entry = &src->v.object->items[i];
								sol_entry *dst_entry = &dst->v.object->items[i];

								dst_entry->key = sol_strdup(src_entry->key);
								if (!dst_entry->key)
										goto error;

								if (!sol_value_copy(&dst_entry->value, &src_entry->value))
										goto error;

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

char *sol_strdup(const char *str) {
		return sol_strndup(str, strlen(str));
}

char *sol_strndup(const char *str, size_t n) {
		size_t len = 0;

		while (len < n && str[len])
				len++;

		char *copy = malloc(len + 1);
		if (!copy)
				return NULL;

		memcpy(copy, str, len);
		copy[len] = '\0';

		return copy;
}
