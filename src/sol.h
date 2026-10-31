#ifndef FILE_H
#define FILE_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

typedef enum {
  SOL_VALUE_NULL,
  SOL_VALUE_BOOL,
  SOL_VALUE_INTEGER,
  SOL_VALUE_FLOAT,
  SOL_VALUE_STRING,
  SOL_VALUE_CHARACTER,
  SOL_VALUE_ARRAY,
  SOL_VALUE_OBJECT,
} sol_value_type;

typedef struct sol_array sol_array;
typedef struct sol_object sol_object;

typedef struct {
  char *data;
  size_t length;
} sol_string;

typedef struct sol_value {
  sol_value_type type;

  union {
    bool boolean;
    long long integer;
    double floating;
    sol_string string;
    char character;
    sol_array *array;
    sol_object *object;
  };
} sol_value;

typedef struct sol_entry {
  char *key;
  sol_value value;
} sol_entry;

typedef struct {
  size_t line;
  size_t column;
  const char *message;
} sol_error;

sol_value *sol_parse(const char *);
void sol_free(sol_value *);

size_t sol_array_size(const sol_array *);
sol_value *sol_array_get(sol_array *, size_t);

size_t sol_object_size(const sol_object *);
sol_value *sol_object_get(sol_object *, const char *);
sol_entry *sol_object_geti(sol_object *, size_t);

#ifdef __cplusplus
}
#endif

#endif /* end of include guard: FILE_H */
