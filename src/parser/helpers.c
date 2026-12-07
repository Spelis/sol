#include <stdlib.h>
#include "parser.h"
#include "lexer/lexer.h"
#include <string.h>

bool sol_parser_advance(sol_parser *p, sol_error *error) {
		do {
				p->current = sol_lexer_next(&p->lexer, error);

				if (p->current.type == SOL_TOK_ERROR)
						return false;

		} while (p->current.type == SOL_TOK_COMMENT);

		return true;
}

char *sol_token_copy(sol_token tok) {
		char *str = malloc(tok.length + 1);

		if (!str)
				return NULL;

		memcpy(str, tok.start, tok.length);
		str[tok.length] = '\0';

		return str;
}

bool sol_parser_match(sol_parser *p, sol_token_type type, sol_error *error) {
		if (p->current.type != type)
				return false;

		return sol_parser_advance(p, error);
}

bool sol_parser_expect(sol_parser *p, sol_token_type type, sol_error *error) {
		if (p->current.type != type)
				return false;

		return sol_parser_advance(p, error);
}
