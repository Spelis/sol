#include "sol.h"
#include <stdio.h>

const char source[] = "{\n"
                      "// Primitive values\n"
                      "null_value null\n"
                      "true_value true\n"
                      "false_value false\n"

                      "// Integers\n"
                      "zero 0\n"
                      "negative -42\n"
                      "large 9223372036854775807\n"
                      "small -9223372036854775808\n"

                      "// Different bases\n"
                      "hex 0xDEADBEEF\n"
                      "binary 0b10101010\n"
                      "octal 0o755\n"

                      "// Digit separators\n"
                      "thousand 1_000\n"
                      "million 1_000_000\n"
                      "hex_separated 0xDEAD_BEEF\n"
                      "binary_separated 0b1010_1010\n"

                      "// Floating point\n"
                      "float 3.141592653589793\n"
                      "negative_float -123.456\n"
                      "leading_decimal .5\n"
                      "trailing_decimal 1.\n"
                      "exponent 1e10\n"
                      "negative_exponent -2.5e-3\n"
                      "tiny 1e-300\n"
                      "huge 1.7976931348623157e308"

                      "// Strings\n"
                      "empty_string \"\"\n"
                      "basic_string \"Hello, world!\"\n"
                      "escaped_string \"Hello\\nWorld\\t!\"\n"
                      "quote_string \"She said: \\\"Hello!\\\"\"\n"
                      "slash_string \"C:\\\\Users\\\\Spelis\\\\Documents\"\n"
                      "control_string \"\\0\\a\\b\\f\\n\\r\\t\\v\""

                      "// Characters\n"
                      "character 'A\n"
                      "newline '\\n\n"
                      "tab '\\t\n"
                      "quote '\\'\n"
                      "null_char '\\0\n"

                      "// Unusual object keys\n"
                      "\"key with spaces\" \"works\"\n"
                      "\"key\\nwith escapes\" \"also works\"\n"
                      "\"123\" \"numeric-looking key\"\n"
                      "\"_\" \"underscore\"\n"

                      "// Empty containers\n"
                      "empty_array []\n"
                      "empty_object {}\n"

                      "// Flat array\n"
                      "numbers [\n"
                      "0 1 2 3 4 5 6 7 8 9\n"
                      "-1 -2 -3 -4 -5\n"
                      "0xFF 0b1010 0o755\n"
                      ".5 1. 1e10\n"
                      "]"

                      "// Mixed array\n"
                      "mixed [\n"
                      "null\n"
                      "true\n"
                      "false\n"
                      "123\n"
                      "3.14\n"
                      "\"string\"\n"
                      "'X\n"
                      "[]\n"
                      "{}\n"
                      "]\n"

                      "// Nested structures\n"
                      "nested {\n"
                      "level1 {\n"
                      "level2 {\n"
                      "level3 {\n"
                      "level4 {\n"
                      "value \"you made it\"\n"
                      "}\n"
                      "}\n"
                      "}\n"
                      "}\n"
                      "}\n"

                      "// Arrays of objects\n"
                      "users [\n"
                      "{\n"
                      "id 1\n"
                      "name \"Alice\"\n"
                      "active true\n"
                      "scores [10 20 30]\n"
                      "}\n"
                      "{\n"
                      "id 2\n"
                      "name \"Bob\"\n"
                      "active false\n"
                      "scores [15 25 35]\n"
                      "}\n"
                      "{\n"
                      "id 3\n"
                      "name \"Charlie\"\n"
                      "active true\n"
                      "scores []\n"
                      "}\n"
                      "]\n"

                      "// Deeply nested arrays\n"
                      "deep_array [\n"
                      "[\n"
                      "[\n"
                      "[\n"
                      "[\n"
                      "[\n"
                      "\"depth\"\n"
                      "]\n"
                      "]\n"
                      "]\n"
                      "]\n"
                      "]\n"
                      "]"

                      "// Repeated values\n"
                      "repeated [\n"
                      "42 42 42 42 42\n"
                      "\"same\" \"same\" \"same\"\n"
                      "true true true true\n"
                      "]\n"

                      "// Larger array\n"
                      "large_array [\n"
                      "0 1 2 3 4 5 6 7 8 9\n"
                      "10 11 12 13 14 15 16 17 18 19\n"
                      "20 21 22 23 24 25 26 27 28 29\n"
                      "30 31 32 33 34 35 36 37 38 39\n"
                      "40 41 42 43 44 45 46 47 48 49\n"
                      "50 51 52 53 54 55 56 57 58 59\n"
                      "60 61 62 63 64 65 66 67 68 69\n"
                      "70 71 72 73 74 75 76 77 78 79\n"
                      "80 81 82 83 84 85 86 87 88 89\n"
                      "90 91 92 93 94 95 96 97 98 99\n"
                      "]\n"
                      "}";

int main(void) {
		sol_value *v;
		sol_error *e = NULL;
		sol_bool success = sol_parse(source, &v, e);

		if (!success) {
				sol_print_error(*e);
				sol_free_error(*e);
				return 1;
		}

		if (sol_value_is(v, SOL_OBJECT)) {
				sol_object *obj = sol_get_value(sol_object *, v, NULL);

				sol_value *ent = sol_object_get(obj, "Hello");

				if (sol_value_is(ent, SOL_STRING)) {
						sol_string s = sol_get_value(char *, ent, NULL);
						printf("Hello, %.*s\n", (int)s.length, s.data);
				}
		}

		sol_free(v);
		return 0;
}
