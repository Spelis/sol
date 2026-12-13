#include "parser.h"
#include "sol.h"
#include "error.h"
#include "value/value.h"
#include <stdlib.h>

static char *sol_parse_key(sol_parser *p, sol_error *error) {
		sol_token token = p->current;

		if (token.type == SOL_TOK_IDENT) {
				sol_parser_advance(p, error);
				return sol_token_copy(token);
		}

		if (token.type == SOL_TOK_STRING) {
				sol_string string;

				if (!sol_decode_string(token, &string, error))
						return NULL;

				sol_parser_advance(p, error);
				return string.data;
		}

		return NULL;
}

bool sol_parse_object(sol_parser *p, sol_value *out, sol_error *error) {
		sol_value temporary = {0};
		sol_object *object = calloc(1, sizeof(*object));

		if (!object)
				return false;

		sol_parser_advance(p, error); // Consume '{'.

		while (p->current.type != SOL_TOK_RBRACE) {
				if (p->current.type == SOL_TOK_EOF || p->current.type == SOL_TOK_ERROR)
						goto error;

				if (p->current.type == SOL_TOK_COMMA) {
						sol_parser_advance(p, error);
						continue;
				}

				char *key = sol_parse_key(p, error);

				if (!key) {
						sol_source_span span = sol_span(p->lexer.source, p->lexer.len, p->lexer.offset - 1, 1);

						sol_set_error(error, (sol_error){
						                         .type = SOL_ERR_OBJ_NOKEY,
						                         .message = sol_format_text(
						                             "Expected an object key on line %zu near column %zu",
						                             p->current.line, p->current.column),
						                         .span = span.source,
						                         .pos = span.pos,
						                         .len = span.len,
						                         .line = p->current.line,
						                     });
						goto error;
				}

				sol_parser_match(p, SOL_TOK_EQUAL, error);

				sol_value value = {0};

				if (!sol_parse_value(p, &value, error)) {
						free(key);
						goto error;
				}

				if (!sol_object_append(object, key, value)) {
						free(key);
						sol_value_free(&value);
						goto error;
				}
		}

		sol_parser_advance(p, error); // Consume '}'.

		*out = (sol_value){
		    .type = SOL_OBJECT,
		    .v.object = object,
		};

		return true;

error:
		temporary = (sol_value){
		    .type = SOL_OBJECT,
		    .v.object = object,
		};

		sol_value_free(&temporary);
		return false;
}
