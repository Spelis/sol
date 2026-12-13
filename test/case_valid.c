#include "sol.h"
#include "case.h"
#include <string.h>
#include <math.h>

int main(void) {
		int failures = 0;

		case_res res;

		TEST_VALUE(true, "[]", sol_array_size(sol_value_get_arr(res.v, NULL)) == 0);

		TEST_VALUE(true, "{}", sol_object_size(sol_value_get_obj(res.v, NULL)) == 0);

		TEST_VALUE(true, "\"Hello, World!\"",
		           strcmp(sol_value_get_str(res.v, NULL).data, "Hello, World!") == 0);

		TEST_VALUE(true, "12345", sol_value_get_int(res.v, NULL) == 12345);

		TEST_VALUE(true, "1_000_000", sol_value_get_int(res.v, NULL) == 1000000);

		TEST_VALUE(true, "-12345", sol_value_get_int(res.v, NULL) == -12345);

		TEST_VALUE(true, "3.14159",
		           sol_value_get_float(res.v, NULL) > 3.14158 &&
		               sol_value_get_float(res.v, NULL) < 3.14160);

		TEST_VALUE(true, ".123454321",
		           sol_value_get_float(res.v, NULL) > 0.12345 &&
		               sol_value_get_float(res.v, NULL) < 0.12346);

		TEST_VALUE(true, "1.", sol_value_get_float(res.v, NULL) == 1.0);

		TEST_VALUE(true, "-.123454321",
		           sol_value_get_float(res.v, NULL) < -0.12345 &&
		               sol_value_get_float(res.v, NULL) > -0.12346);

		TEST_VALUE(true, "1.25e-10",
		           sol_value_get_float(res.v, NULL) > 1.24e-10 &&
		               sol_value_get_float(res.v, NULL) < 1.26e-10);

		TEST_VALUE(true, "0xFF", sol_value_get_int(res.v, NULL) == 255);

		TEST_VALUE(true, "0b101010", sol_value_get_int(res.v, NULL) == 42);

		TEST_VALUE(true, "0o755", sol_value_get_int(res.v, NULL) == 493);

		TEST_VALUE(true, "-0xFF", sol_value_get_int(res.v, NULL) == -255);

		TEST_VALUE(true, "-0b101010", sol_value_get_int(res.v, NULL) == -42);

		TEST_VALUE(true, "-0o755", sol_value_get_int(res.v, NULL) == -493);

		TEST_VALUE(true, "true", sol_value_get_bool(res.v, NULL) == true);

		TEST_VALUE(true, "null", sol_value_is(res.v, SOL_NULL));

		TEST_VALUE(true, "'!", sol_value_get_char(res.v, NULL) == '!');

		TEST_VALUE(true, "'\\n", sol_value_get_char(res.v, NULL) == '\n');

		TEST_VALUE(true, "0", sol_value_get_int(res.v, NULL) == 0);

		TEST_VALUE(true, "-0", sol_value_get_int(res.v, NULL) == 0);

		TEST_VALUE(true, "+123", sol_value_get_int(res.v, NULL) == 123);

		TEST_VALUE(true, "NaN", sol_value_get_float(res.v, NULL) != NAN); // NaN is weird...

		TEST_VALUE(true, "infinite", sol_value_get_float(res.v, NULL) == INFINITY);

		TEST_VALUE(true, "-infinite", sol_value_get_float(res.v, NULL) == -INFINITY);

		TEST_VALUE(true, "+infinite", sol_value_get_float(res.v, NULL) == INFINITY);

		TEST_VALUE(true, "{infinitefoo 0}",
		           sol_value_get_int(sol_object_get(sol_value_get_obj(res.v, NULL), "infinitefoo"),
		                             NULL) == 0);

		return failures;
}
