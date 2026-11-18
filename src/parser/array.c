#include "sol.h"
#include "parser.h"
#include "value/value.h"
#include <stdlib.h>

bool sol_parse_array(sol_parser *p, sol_value *out, sol_error *error) {
		sol_value temporary = {0};
		sol_array *array = calloc(1, sizeof(*array));

		if (!array)
				return false;

		if (!sol_parser_advance(p, error)) {
				free(array);
				return false;
		}

		while (p->current.type != SOL_TOK_RBRACKET) {
				if (p->current.type == SOL_TOK_EOF) {
						sol_set_error(error, SOL_ERR_UNEXPECTED,
						              sol_format_text("Unexpected EOF. Expected ']'."));
						goto error;
				}

				if (p->current.type == SOL_TOK_COMMA) {
						sol_parser_advance(p, error);
						continue;
				}

				sol_value value;

				if (!sol_parse_value(p, &value, error))
						goto error;

				if (!sol_array_append(array, &value)) {
						sol_value_free(&value);
						goto error;
				}

				sol_value_free(&value);
		}

		sol_parser_advance(p, error); // Consume ']'.

		*out = (sol_value){
		    .type = SOL_ARRAY,
		    .v.array = array,
		};

		return true;

error:
		temporary = (sol_value){
		    .type = SOL_ARRAY,
		    .v.array = array,
		};

		sol_value_free(&temporary);
		return false;
}
