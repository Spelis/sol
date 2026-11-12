#include "sol.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SOL_HASH_EMPTY UINT64_MAX

struct sol_array {
	sol_value *items;
	size_t count;
	size_t capacity;
};

typedef struct {
	uint64_t hash;
	size_t index;
} sol_hash_entry;

struct sol_object {
	sol_entry *items;
	size_t count;
	size_t capacity;

	sol_hash_entry *table;
	size_t table_capacity;
};

struct sol_value {
	sol_type type;

	union {
		bool boolean;
		long long integer;
		double floating;
		sol_string string;
		char character;
		sol_array *array;
		sol_object *object;
	} v;
};

struct sol_entry {
	char *key;
	sol_value value;
};

typedef enum {
	SOL_TOK_EOF,
	SOL_TOK_ERROR,

	SOL_TOK_IDENT,
	SOL_TOK_STRING,
	SOL_TOK_CHARACTER,
	SOL_TOK_INTEGER,
	SOL_TOK_FLOAT,

	SOL_TOK_TRUE,
	SOL_TOK_FALSE,
	SOL_TOK_NULL,

	SOL_TOK_LBRACE,
	SOL_TOK_RBRACE,
	SOL_TOK_LBRACKET,
	SOL_TOK_RBRACKET,

	SOL_TOK_EQUAL,
	SOL_TOK_COMMA,
} sol_token_type;

typedef struct {
	sol_token_type type;
	const char *start;
	size_t length;

	size_t line;
	size_t column;

	char character;
} sol_token;

typedef struct {
	const char *source;
	size_t offset;

	size_t line;
	size_t column;
} sol_lexer;

// General helpers
bool sol_escape(char c, char *out);
bool sol_object_append(sol_object *object, char *key, sol_value value);
void sol_value_free(sol_value *value);
void sol_set_error(sol_error *, sol_error_type, char *);
bool sol_value_copy(sol_value *dst, const sol_value *src);

uint64_t sol_hash(const char *str);

sol_token sol_lexer_next(sol_lexer *l, sol_error *);
// Lexer parts
sol_token
sol_lexer_number(sol_lexer *l, size_t start, size_t line, size_t column, sol_error *error);

// Lexer Helpers
void sol_lexer_init(sol_lexer *l, const char *source);
void sol_lexer_skip(sol_lexer *l);
char sol_lexer_peek(sol_lexer *l);
char sol_lexer_advance(sol_lexer *l);
sol_token
sol_lexer_token(sol_lexer *l, sol_token_type type, size_t start, size_t line, size_t column);
bool sol_is_ident_continue(char c);
bool sol_is_ident_start(char c);
bool sol_lexer_escape(sol_lexer *l, char *out);
bool sol_lexer_match(sol_lexer *l, char expected);

// Parser
typedef struct {
	sol_lexer lexer;
	sol_token current;
} sol_parser;

// Parser stuff
bool sol_parse_value(sol_parser *p, sol_value *out, sol_error *error);
bool sol_parse_number(sol_parser *p, sol_value *out, sol_error *error);
bool sol_parse_primitive(sol_parser *p, sol_value *out, sol_error *error);
bool sol_parse_array(sol_parser *p, sol_value *out, sol_error *error);
bool sol_parse_object(sol_parser *p, sol_value *out, sol_error *error);

bool sol_decode_string(sol_token token, sol_string *out, sol_error *error);

// Parser helpers
bool sol_parser_advance(sol_parser *p, sol_error *);
char *sol_token_copy(sol_token tok);
bool sol_parser_match(sol_parser *p, sol_token_type type, sol_error *);
bool sol_parser_expect(sol_parser *p, sol_token_type type, sol_error *);

char *sol_strdup(const char *str);
