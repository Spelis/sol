#include "sol.h"
#include "sol_internal.h"
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

void sol_value_free(sol_value *value) {
  if (!value)
    return;

  switch (value->type) {
  case SOL_STRING:
    free(value->string.data);
    break;

  case SOL_ARRAY:
    if (value->array) {
      for (size_t i = 0; i < value->array->count; i++)
        sol_value_free(&value->array->items[i]);

      free(value->array->items);
      free(value->array);
    }
    break;

  case SOL_OBJECT:
    if (value->object) {
      for (size_t i = 0; i < value->object->count; i++) {
        free(value->object->items[i].key);
        sol_value_free(&value->object->items[i].value);
      }

      free(value->object->items);
      free(value->object);
    }
    break;

  default:
    break;
  }

  *value = (sol_value){0};
}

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
    dst->boolean = src->boolean;
    break;

  case SOL_INTEGER:
    dst->integer = src->integer;
    break;

  case SOL_FLOAT:
    dst->floating = src->floating;
    break;

  case SOL_CHARACTER:
    dst->character = src->character;
    break;

  case SOL_STRING:
    dst->string.length = src->string.length;
    dst->string.data = malloc(src->string.length + 1);

    if (!dst->string.data)
      goto error;

    memcpy(dst->string.data, src->string.data, src->string.length);
    dst->string.data[src->string.length] = '\0';
    break;

  case SOL_ARRAY:
    if (!src->array)
      break;

    dst->array = calloc(1, sizeof(*dst->array));
    if (!dst->array)
      goto error;

    if (src->array->count) {
      dst->array->items = calloc(src->array->count, sizeof(*dst->array->items));

      if (!dst->array->items)
        goto error;

      dst->array->capacity = src->array->count;

      for (size_t i = 0; i < src->array->count; i++) {
        if (!sol_value_copy(&dst->array->items[i], &src->array->items[i]))
          goto error;

        dst->array->count++;
      }
    }
    break;

  case SOL_OBJECT:
    if (!src->object)
      break;

    dst->object = calloc(1, sizeof(*dst->object));
    if (!dst->object)
      goto error;

    if (src->object->count) {
      dst->object->items =
          calloc(src->object->count, sizeof(*dst->object->items));

      if (!dst->object->items)
        goto error;

      dst->object->capacity = src->object->count;

      for (size_t i = 0; i < src->object->count; i++) {
        sol_entry *src_entry = &src->object->items[i];
        sol_entry *dst_entry = &dst->object->items[i];

        dst_entry->key = strdup(src_entry->key);
        if (!dst_entry->key)
          goto error;

        if (!sol_value_copy(&dst_entry->value, &src_entry->value))
          goto error;

        dst->object->count++;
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
  if (!value)
    return;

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

const char *sol_entry_key(const sol_entry *entry) { return entry->key; }

const sol_value *sol_entry_value(const sol_entry *entry) {
  return &entry->value;
}

sol_type sol_value_type(const sol_value *v) { return v->type; }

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
void sol_free_error(sol_error e) { free(e.message); }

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
