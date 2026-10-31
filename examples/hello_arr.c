#include "sol.h"
#include <stdio.h>

int main(void) {
  const char source[] = "[\"Hello\" \", \" \"World\", '! '\\n]";

  sol_value *res = sol_parse(source);

  if (!res)
    return 1;

  if (res->type == SOL_VALUE_ARRAY) {
    sol_array *arr = res->array;

    for (size_t i = 0; i < sol_array_size(arr); i++) {
      sol_value *val = sol_array_get(arr, i);

      if (val->type == SOL_VALUE_STRING) {
        printf("%.*s", (int)val->string.length, val->string.data);
      } else if (val->type == SOL_VALUE_CHARACTER) {
        printf("%c", val->character);
      }
    }
  }

  sol_free(res);
  return 0;
}
