#include "sol.h"

int main(void) {
  const char source[] = "{Hello \"World!\"}";

  sol_value *val = sol_parse(source);
  if (!val)
    return 1;

  if (val->type == SOL_VALUE_OBJECT) {
    sol_object *obj = val->object;

    sol_value *ent = sol_object_get(obj, "Hello");
    if (ent && ent->type == SOL_VALUE_STRING) {
      printf("Hello, %.*s\n", (int)ent->string.length, ent->string.data);
    }
  }

  sol_free(val);
  return 0;
}
