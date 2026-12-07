#pragma once
#include "error.h"
#include "sol.h"
#include <stdbool.h>
#include <stddef.h>

typedef enum {
		SOL_TOK_EOF,
		SOL_TOK_ERROR,
		SOL_TOK_COMMENT,

		SOL_TOK_IDENT,
		SOL_TOK_STRING,
		SOL_TOK_CHARACTER,
		SOL_TOK_INTEGER,
		SOL_TOK_FLOAT,

		SOL_TOK_TRUE,
		SOL_TOK_FALSE,
		SOL_TOK_NULL,
		SOL_TOK_INF,
		SOL_TOK_NAN,

		SOL_TOK_LBRACE,
		SOL_TOK_RBRACE,
		SOL_TOK_LBRACKET,
		SOL_TOK_RBRACKET,

		SOL_TOK_EQUAL,
		SOL_TOK_COMMA,
} sol_token_type;

enum {
		SOL_COMMENT_LINE,
		SOL_COMMENT_LINE_HASH,
		SOL_COMMENT_BLOCK,
};

typedef struct {
		sol_token_type type;
		const char *start;
		size_t length;

		size_t line;
		size_t column;

		union {
				// pretty sure all of these except character are unused currently...
				char character;
				struct {
						sol_int value;
						unsigned int base;
				} integer;
				int comment_type;
		} repr;
} sol_token;

typedef struct {
		const char *source;
		size_t offset;
		size_t len;

		size_t line;
		size_t column;
} sol_lexer;

void sol_lexer_init(sol_lexer *l, const char *source);
void sol_lexer_skip(sol_lexer *l);
char sol_lexer_peek(sol_lexer *l);
char sol_lexer_advance(sol_lexer *l);
sol_token sol_lexer_token(sol_lexer *l, sol_token_type type, size_t start, size_t line,
                          size_t column);

bool sol_is_ident_continue(char c);
bool sol_is_ident_start(char c);
ptrdiff_t sol_lexer_escape(sol_lexer *l, char *out);
bool sol_lexer_match(sol_lexer *l, char expected);

sol_token sol_lexer_next(sol_lexer *l, sol_error *);
sol_token sol_lexer_number(sol_lexer *l, size_t start, size_t line, size_t column,
                           sol_error *error);
bool sol_lexer_starts_number(sol_lexer *l);

ptrdiff_t sol_escape(const char **c, char *out);

const char *sol_tok2str(sol_token_type);
