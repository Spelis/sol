#include "sol_internal.h"
#include <stdlib.h>

bool sol_array_append(sol_array *array, sol_value value) {
  if (array->count == array->capacity) {
    size_t capacity = array->capacity ? array->capacity * 2 : 8;

    sol_value *items = realloc(array->items, capacity * sizeof(*items));

    if (!items)
      return false;

    array->items = items;
    array->capacity = capacity;
  }

  array->items[array->count++] = value;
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
