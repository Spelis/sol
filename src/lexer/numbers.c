#include "lexer.h"
#include "error.h"
#include <ctype.h>
#include <stdbool.h>

static bool is_digit_base(char c, unsigned int base) {
		if (c >= '0' && c <= '9')
				return (unsigned int)(c - '0') < base;

		if (c >= 'a' && c <= 'f')
				return (unsigned int)(c - 'a' + 10) < base;

		if (c >= 'A' && c <= 'F')
				return (unsigned int)(c - 'A' + 10) < base;

		return false;
}

static bool sol_lexer_digits(sol_lexer *l, unsigned int base) {
		bool digit = false;

		while (is_digit_base(sol_lexer_peek(l), base) || sol_lexer_peek(l) == '_') {
				if (sol_lexer_peek(l) == '_') {
						if (!digit)
								return false;

						sol_lexer_advance(l);

						if (!is_digit_base(sol_lexer_peek(l), base))
								return false;
				} else {
						digit = true;
						sol_lexer_advance(l);
				}
		}

		return digit;
}

static sol_token sol_lexer_number_error(sol_lexer *l, size_t start, size_t line, size_t column,
                                        sol_error *error) {
		sol_token token = sol_lexer_token(l, SOL_TOK_ERROR, start, line, column);

		sol_source_span span = sol_span(l->source, l->len, start, token.length);

		sol_set_error(error, (sol_error){
		                         .type = SOL_ERR_INVALID_NUMBER,
		                         .message = sol_format_text("Invalid number at %zu:%zu", line, column),
		                         .span = span.source,
		                         .pos = span.pos,
		                         .len = span.len,
		                         .line = l->line,
		                     });

		return token;
}

sol_token sol_lexer_number(sol_lexer *l, size_t start, size_t line, size_t column,
                           sol_error *error) {
		bool floating = false;

		if (sol_lexer_peek(l) == '+' || sol_lexer_peek(l) == '-')
				sol_lexer_advance(l);

		if (sol_lexer_peek(l) == '0') {
				sol_lexer_advance(l);

				unsigned int base = 0;

				switch (sol_lexer_peek(l)) {
				case 'x':
				case 'X':
						base = 16;
						break;
				case 'b':
				case 'B':
						base = 2;
						break;
				case 'o':
				case 'O':
						base = 8;
						break;
				}

				if (base) {
						sol_lexer_advance(l);

						if (!sol_lexer_digits(l, base))
								return sol_lexer_number_error(l, start, line, column, error);

						return sol_lexer_token(l, SOL_TOK_INTEGER, start, line, column);
				}
		} else if (sol_lexer_peek(l) != '.') {
				if (!sol_lexer_digits(l, 10))
						return sol_lexer_number_error(l, start, line, column, error);
		}

		if (sol_lexer_peek(l) == '.') {
				floating = true;
				sol_lexer_advance(l);

				if (isdigit((unsigned char)sol_lexer_peek(l))) {
						if (!sol_lexer_digits(l, 10))
								return sol_lexer_token(l, SOL_TOK_ERROR, start, line, column);
				}
		}

		if (sol_lexer_peek(l) == 'e' || sol_lexer_peek(l) == 'E') {
				floating = true;
				sol_lexer_advance(l);

				if (sol_lexer_peek(l) == '+' || sol_lexer_peek(l) == '-')
						sol_lexer_advance(l);

				if (!sol_lexer_digits(l, 10))
						return sol_lexer_number_error(l, start, line, column, error);
		}

		return sol_lexer_token(l, floating ? SOL_TOK_FLOAT : SOL_TOK_INTEGER, start, line, column);
}

bool sol_lexer_starts_number(sol_lexer *l) {
		size_t i = l->offset;
		const char *s = l->source;

		if (s[i] == '+' || s[i] == '-')
				i++;

		return isdigit((unsigned char)s[i]) || (s[i] == '.' && isdigit((unsigned char)s[i + 1]));
}
