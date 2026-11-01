#include "sol_internal.h"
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

bool sol_object_append(sol_object *object, char *key, sol_value value) {
  if (object->count == object->capacity) {
    size_t capacity = object->capacity ? object->capacity * 2 : 8;

    sol_entry *items = realloc(object->items, capacity * sizeof(*items));

    if (!items)
      return false;

    object->items = items;
    object->capacity = capacity;
  }

  object->items[object->count++] = (sol_entry){
      .key = key,
      .value = value,
  };

  return true;
}

bool sol_object_set(sol_object *object, const char *key, sol_value *value) {
  if (!object || !key)
    return false;

  char *key_copy = strdup(key);
  if (!key_copy)
    return false;

  for (size_t i = 0; i < object->count; i++) {
    if (strcmp(object->items[i].key, key) == 0) {
      free(key_copy);
      sol_value_free(&object->items[i].value);
      object->items[i].value = *value;
      *value = (sol_value){0};
      return true;
    }
  }

  sol_entry *items =
      realloc(object->items, sizeof(*object->items) * (object->count + 1));

  if (!items) {
    free(key_copy);
    return false;
  }

  object->items = items;
  object->items[object->count++] = (sol_entry){
      .key = key_copy,
      .value = *value,
  };
  *value = (sol_value){0};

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

size_t sol_object_size(const sol_object *object) {
  return object ? object->count : 0;
}

sol_value *sol_object_get(const sol_object *object, const char *key) {
  if (!object || !key)
    return NULL;

  for (size_t i = 0; i < object->count; i++) {
    if (strcmp(object->items[i].key, key) == 0)
      return &object->items[i].value;
  }

  return NULL;
}

sol_entry *sol_object_geti(const sol_object *object, size_t index) {
  if (!object || index >= object->count)
    return NULL;

  return &object->items[index];
}

bool sol_object_deli(sol_object *object, size_t index) {
  if (!object || index >= object->count)
    return false;

  sol_entry e = object->items[index];
  sol_value_free(&e.value);

  memmove(&object->items[index], &object->items[index + 1],
          (object->count - index - 1) * sizeof(sol_entry));

  object->count--;
  return true;
}

bool sol_object_del(sol_object *object, const char *key) {
  if (!object || !key)
    return NULL;

  for (size_t i = 0; i < object->count; i++) {
    if (strcmp(object->items[i].key, key) == 0)
      return sol_object_deli(object, i);
  }

  return false;
}

bool sol_array_del(sol_array *array, size_t idx) {
  // fuck it i'll implement this tomorrow afternoon it's sunday on a school
  // night
}
