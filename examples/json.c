#define SOL_FORMAT_IMPL
#include "../extras/sol_format.h"
#include "sol.h"

static const char *source =
    "{\"string\":\"Hello, "
    "World!\",\"int\":123,\"float\":12.34,\"bool\":true,\"nil\":null,\"list\":["
    "\"Hi\",234,34.98],\"object\":{\"member\":\"I'm a member!\"}}";

int main(void) {
  sol_value *v = NULL;
  sol_error *e = NULL;

  if (!sol_parse(source, &v, e)) {
    if (e) {
      sol_print_error(*e);
      sol_free_error(*e);
    }
    return 1;
  }

  char *fmt = sol_format(v, &SOL_FORMAT_JSON);
  if (!fmt) {
    sol_free(v);
    return 1;
  }

  puts(fmt);

  free(fmt);
  sol_free(v);

  return 0;
}
