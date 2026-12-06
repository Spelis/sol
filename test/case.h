#include "sol.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct {
		sol_value *v;
		sol_error_type e;
		bool r;
} case_res;

#define CHECK(expression)                                                                          \
		do {                                                                                           \
				if (!(expression))                                                                         \
						failures++;                                                                            \
		} while (0)

#define TEST_VALUE(expected, source, expression)                                                   \
		do {                                                                                           \
				res = test_parse(source, expected);                                                        \
				if (res.r && expected && res.v) {                                                          \
						CHECK(expression);                                                                     \
				} else if (res.r != expected) {                                                            \
						failures++;                                                                            \
				}                                                                                          \
				if (res.v)                                                                                 \
						sol_free(res.v);                                                                       \
		} while (0)

#define TEST_ERROR(source, expected_error)                                                         \
		do {                                                                                           \
				res = test_parse(source, false);                                                           \
				if (res.r) {                                                                               \
						CHECK(res.e == expected_error);                                                        \
				} else {                                                                                   \
						failures++;                                                                            \
				}                                                                                          \
		} while (0)

static case_res test_parse(const char *source, bool expected) {
		sol_value *v = NULL;
		sol_error error = {0};

		bool success = sol_parse(source, &v, &error);

		if (success != expected) {
				printf("  Input: %s\n", source);
				printf("  Expected: %s\n", expected ? "success" : "failure");
				printf("  Got: %s\n", success ? "success" : "failure");

				if (error.message)
						sol_print_error(error);

				if (v)
						sol_free(v);

				sol_error_type type = error.type;

				if (error.message)
						sol_free_error(error);

				return (case_res){NULL, type, false};
		}

		if (error.message)
				sol_free_error(error);

		return (case_res){success ? v : NULL, error.type, true};
}
