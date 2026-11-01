#define SOL_FORMAT_IMPL
#include "../extras/sol_format.h"
#include "sol.h"

char *read_file(FILE *file) {
  if (!file)
    return NULL;

  size_t capacity = 4096;
  size_t length = 0;

  char *buffer = malloc(capacity);
  if (!buffer)
    return NULL;

  for (;;) {
    if (length + 1 >= capacity) {
      capacity *= 2;

      char *tmp = realloc(buffer, capacity);
      if (!tmp) {
        free(buffer);
        return NULL;
      }

      buffer = tmp;
    }

    size_t n = fread(buffer + length, 1, capacity - length - 1, file);
    length += n;

    if (n == 0) {
      if (ferror(file)) {
        free(buffer);
        return NULL;
      }

      break;
    }
  }

  buffer[length] = '\0';
  return buffer;
}

int main(void) {
  char *source = read_file(stdin);

  sol_value *val = NULL;
  sol_error *err = NULL;

  if (!sol_parse(source, &val, err)) {
    if (err) {
      sol_print_error(*err);
      sol_free_error(*err);
    }
    return 1;
  }

  char *fmt = sol_format(val, &SOL_FORMAT_JSON);

  if (!fmt) {
    free(source);
    sol_free(val);
    return 1;
  }
  puts(fmt);

  free(fmt);
  free(source);
  sol_free(val);
  return 0;
}
