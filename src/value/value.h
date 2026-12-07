#include "sol.h"

void sol_value_free(sol_value *value);
void sol_free(sol_value *value);

char *sol_strdup(const char *str);
char *sol_strndup(const char *str, size_t n);

bool sol_value_copy(sol_value *dst, const sol_value *src);

bool sol_object_append(sol_object *object, char *key, sol_value value);
