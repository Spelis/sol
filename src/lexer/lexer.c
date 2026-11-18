#include "lexer.h"
#include "error.h"
#include <stdbool.h>
#include <string.h>

sol_token sol_lexer_next(sol_lexer *l, sol_error *error) {
		sol_lexer_skip(l);

		size_t start = l->offset;
		size_t line = l->line;
		size_t column = l->column;

		char c = sol_lexer_peek(l);

		if (!c)
				return sol_lexer_token(l, SOL_TOK_EOF, start, line, column);

		if (sol_lexer_starts_number(l))
				return sol_lexer_number(l, start, line, column, error);

		switch (c) {
		case '{':
				sol_lexer_advance(l);
				return sol_lexer_token(l, SOL_TOK_LBRACE, start, line, column);
		case '}':
				sol_lexer_advance(l);
				return sol_lexer_token(l, SOL_TOK_RBRACE, start, line, column);
		case '[':
				sol_lexer_advance(l);
				return sol_lexer_token(l, SOL_TOK_LBRACKET, start, line, column);
		case ']':
				sol_lexer_advance(l);
				return sol_lexer_token(l, SOL_TOK_RBRACKET, start, line, column);
		case '=':
		case ':':
				sol_lexer_advance(l);
				return sol_lexer_token(l, SOL_TOK_EQUAL, start, line, column);
		case ',':
				sol_lexer_advance(l);
				return sol_lexer_token(l, SOL_TOK_COMMA, start, line, column);
		case '\'': {
				sol_lexer_advance(l);

				char value;

				if (sol_lexer_peek(l) == '\\') {
						if (!sol_lexer_escape(l, &value)) {
								sol_set_error(error, SOL_ERR_INVALID_ESCAPE,
								              sol_format_text("Invalid character escape at %zu:%zu", line, column));

								return sol_lexer_token(l, SOL_TOK_ERROR, start, line, column);
						}
				} else {
						value = sol_lexer_peek(l);

						if (!value || value == '\n' || (unsigned char)value > 127) {
								sol_set_error(
								    error, SOL_ERR_INVALID_CHARACTER,
								    sol_format_text("Invalid character literal at %zu:%zu", line, column));

								return sol_lexer_token(l, SOL_TOK_ERROR, start, line, column);
						}

						sol_lexer_advance(l);
				}

				sol_token tok = sol_lexer_token(l, SOL_TOK_CHARACTER, start, line, column);
				tok.character = value;

				return tok;
		}
		case '"': {
				sol_lexer_advance(l);

				while (sol_lexer_peek(l) != '"') {
						c = sol_lexer_peek(l);

						if (!c || c == '\n') {
								sol_set_error(error, SOL_ERR_UNTERMINATED_STRING,
								              sol_format_text("Unterminated string at %zu:%zu", line, column));

								return sol_lexer_token(l, SOL_TOK_ERROR, start, line, column);
						}

						if (c == '\\') {
								char escaped;

								if (!sol_lexer_escape(l, &escaped)) {
										sol_set_error(
										    error, SOL_ERR_INVALID_ESCAPE,
										    sol_format_text("Invalid escape sequence at %zu:%zu", l->line, l->column));

										return sol_lexer_token(l, SOL_TOK_ERROR, start, line, column);
								}

								continue;
						}

						if ((unsigned char)c > 127) {
								sol_set_error(error, SOL_ERR_INVALID_CHARACTER,
								              sol_format_text("Invalid character at %zu:%zu", l->line, l->column));

								return sol_lexer_token(l, SOL_TOK_ERROR, start, line, column);
						}

						sol_lexer_advance(l);
				}

				sol_lexer_advance(l);

				return sol_lexer_token(l, SOL_TOK_STRING, start, line, column);
		}
		}

		if (sol_is_ident_start(c)) {
				sol_lexer_advance(l);

				while (sol_is_ident_continue(sol_lexer_peek(l)))
						sol_lexer_advance(l);

				sol_token tok = sol_lexer_token(l, SOL_TOK_IDENT, start, line, column);

				if (tok.length == 4 && !strncmp(tok.start, "true", 4))
						tok.type = SOL_TOK_TRUE;
				else if (tok.length == 5 && !strncmp(tok.start, "false", 5))
						tok.type = SOL_TOK_FALSE;
				else if (tok.length == 4 && !strncmp(tok.start, "null", 4))
						tok.type = SOL_TOK_NULL;

				return tok;
		}

		sol_set_error(error, SOL_ERR_INVALID_TOKEN,
		              sol_format_text("Unexpected character '%c' at %zu:%zu", c, line, column));

		sol_lexer_advance(l);

		return sol_lexer_token(l, SOL_TOK_ERROR, start, line, column);
}
