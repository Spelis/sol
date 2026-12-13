#include "sol.h"

const char *sol_type2str(sol_type t) {
		switch (t) {
		case SOL_NULL:
				return "null";
		case SOL_BOOL:
				return "bool";
		case SOL_INTEGER:
				return "integer";
		case SOL_FLOAT:
				return "float";
		case SOL_STRING:
				return "string";
		case SOL_CHARACTER:
				return "character";
		case SOL_ARRAY:
				return "array";
		case SOL_OBJECT:
				return "object";
		}

		return "unknown";
}

const char *sol_etype2str(sol_error_type e) {
		switch (e) {
		case SOL_ERR_NONE:
				return "NONE";
		case SOL_ERR_UNEXPECTED:
				return "UNEXPECTED";
		case SOL_ERR_OBJ_NOKEY:
				return "NOKEY";
		case SOL_ERR_OOM:
				return "OOM";
		case SOL_ERR_INVALID_ARGUMENT:
				return "INVALID_ARGUMENT";
		case SOL_ERR_INVALID_NUMBER:
				return "INVALID_NUMBER";
		case SOL_ERR_INVALID_STRING:
				return "INVALID_STRING";
		case SOL_ERR_INVALID_TOKEN:
				return "INVALID_TOKEN";
		case SOL_ERR_INVALID_ESCAPE:
				return "INVALID_ESCAPE";
		case SOL_ERR_INVALID_CHARACTER:
				return "INVALID_CHARACTER";
		case SOL_ERR_UNTERMINATED_STRING:
				return "UNTERMINATED_STRING";
		case SOL_ERR_WRONG_TYPE:
				return "WRONG_TYPE";
		}

		return "UNKNOWN_ERROR";
}

const char *sol_tok2str(sol_token_type t) {
		switch (t) {
		case SOL_TOK_EOF:
				return "EOF";
		case SOL_TOK_ERROR:
				return "Error";
		case SOL_TOK_IDENT:
				return "Identifier";
		case SOL_TOK_STRING:
				return "String";
		case SOL_TOK_CHARACTER:
				return "Character";
		case SOL_TOK_INTEGER:
				return "Integer";
		case SOL_TOK_FLOAT:
				return "Float";
		case SOL_TOK_TRUE:
				return "True";
		case SOL_TOK_FALSE:
				return "False";
		case SOL_TOK_NULL:
				return "Null";
		case SOL_TOK_LBRACE:
				return "Left curly brace";
		case SOL_TOK_RBRACE:
				return "Right curly brace";
		case SOL_TOK_LBRACKET:
				return "Left bracket";
		case SOL_TOK_RBRACKET:
				return "Right bracket";
		case SOL_TOK_EQUAL:
				return "Assignment";
		case SOL_TOK_COMMA:
				return "Comma";
		case SOL_TOK_POS_INFINITY:
				return "Infinity";
		case SOL_TOK_NEG_INFINITY:
				return "Negative Infinity";
		case SOL_TOK_NAN:
				return "NaN";
		case SOL_TOK_COMMENT:
				return "Comment";
		}

		return "Unknown";
}
