#include "sol.h"

int main(void) {
  sol_value *v = sol_new_value(sol_array *, "iiiiiiiii", 12, 23, 34, 45, 56, 67,
                               78, 89, 90);

  sol_set_value(int, sol_array_get(sol_get_value(sol_array *, v), 3), 2026);

  sol_array *a = sol_get_value(sol_array *, v);
  for (size_t i = 0; i < sol_array_size(a); i++) {
    sol_value *n = sol_array_get(a, i);

    printf("%lld\n", sol_get_value(int, n));
  }

  sol_free(v);
}
