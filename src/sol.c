#include "sol.h"
#include "sol_internal.h"
#include <stdlib.h>
#include <string.h>

void sol_value_free(sol_value *value) {
  if (!value)
    return;

  switch (value->type) {
  case SOL_VALUE_STRING:
    free(value->string.data);
    break;

  case SOL_VALUE_ARRAY:
    if (value->array) {
      for (size_t i = 0; i < value->array->count; i++)
        sol_value_free(&value->array->items[i]);

      free(value->array->items);
      free(value->array);
    }
    break;

  case SOL_VALUE_OBJECT:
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

size_t sol_array_size(const sol_array *array) {
  return array ? array->count : 0;
}

sol_value *sol_array_get(sol_array *array, size_t index) {
  if (!array || index >= array->count)
    return NULL;

  return &array->items[index];
}

size_t sol_object_size(const sol_object *object) {
  return object ? object->count : 0;
}

sol_value *sol_object_get(sol_object *object, const char *key) {
  if (!object || !key)
    return NULL;

  for (size_t i = 0; i < object->count; i++) {
    if (strcmp(object->items[i].key, key) == 0)
      return &object->items[i].value;
  }

  return NULL;
}

sol_entry *sol_object_geti(sol_object *array, size_t index) {
  if (!array || index >= array->count)
    return NULL;

  return &array->items[index];
}
