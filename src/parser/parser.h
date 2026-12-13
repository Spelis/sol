#include "types.h"
#include <stddef.h>

/**
 * @brief Structure representing the parser.
 */
typedef struct {
		sol_lexer lexer;   /**< The lexer used by the parser. */
		sol_token current; /**< The current token being processed. */
} sol_parser;

/**
 * @brief Advances the parser to the next token.
 *
 * This function advances the parser to the next token and handles any errors encountered during the
 * process.
 *
 * @param p Pointer to the sol_parser to advance.
 * @param error Pointer to a sol_error to store any errors encountered.
 * @return A boolean indicating success or failure.
 */
bool sol_parser_advance(sol_parser *p, sol_error *error);

/**
 * @brief Copies a token.
 *
 * This function creates a duplicate of the given token.
 *
 * @param tok The token to copy.
 * @return A pointer to the duplicated token.
 */
char *sol_token_copy(sol_token tok);

/**
 * @brief Matches the current token against a specified type.
 *
 * This function checks if the current token matches the specified type and advances the parser if
 * it does.
 *
 * @param p Pointer to the sol_parser to match against.
 * @param type The token type to match.
 * @param error Pointer to a sol_error to store any errors encountered.
 * @return A boolean indicating success or failure.
 */
bool sol_parser_match(sol_parser *p, sol_token_type type, sol_error *error);

/**
 * @brief Expects the current token to be of a specified type.
 *
 * This function checks if the current token is of the specified type and advances the parser if it
 * is. If the token type does not match, an error is recorded.
 *
 * @param p Pointer to the sol_parser to expect the token from.
 * @param type The token type to expect.
 * @param error Pointer to a sol_error to store any errors encountered.
 * @return A boolean indicating success or failure.
 */
bool sol_parser_expect(sol_parser *p, sol_token_type type, sol_error *error);

/**
 * @brief Parses a value from the input.
 *
 * This function parses a value from the input and stores it in the provided sol_value.
 *
 * @param p Pointer to the sol_parser to use for parsing.
 * @param out Pointer to the sol_value to store the parsed value.
 * @param error Pointer to a sol_error to store any errors encountered.
 * @return A boolean indicating success or failure.
 */
bool sol_parse_value(sol_parser *p, sol_value *out, sol_error *error);

/**
 * @brief Parses a number from the input.
 *
 * This function parses a number from the input and stores it in the provided sol_value.
 *
 * @param p Pointer to the sol_parser to use for parsing.
 * @param out Pointer to the sol_value to store the parsed number.
 * @param error Pointer to a sol_error to store any errors encountered.
 * @return A boolean indicating success or failure.
 */
bool sol_parse_number(sol_parser *p, sol_value *out, sol_error *error);

/**
 * @brief Parses a primitive value from the input.
 *
 * This function parses a primitive value (e.g., string, number, boolean) from the input and stores
 * it in the provided sol_value.
 *
 * @param p Pointer to the sol_parser to use for parsing.
 * @param out Pointer to the sol_value to store the parsed primitive value.
 * @param error Pointer to a sol_error to store any errors encountered.
 * @return A boolean indicating success or failure.
 */
bool sol_parse_primitive(sol_parser *p, sol_value *out, sol_error *error);

/**
 * @brief Parses an array from the input.
 *
 * This function parses an array from the input and stores it in the provided sol_value.
 *
 * @param p Pointer to the sol_parser to use for parsing.
 * @param out Pointer to the sol_value to store the parsed array.
 * @param error Pointer to a sol_error to store any errors encountered.
 * @return A boolean indicating success or failure.
 */
bool sol_parse_array(sol_parser *p, sol_value *out, sol_error *error);

/**
 * @brief Parses an object from the input.
 *
 * This function parses an object from the input and stores it in the provided sol_value.
 *
 * @param p Pointer to the sol_parser to use for parsing.
 * @param out Pointer to the sol_value to store the parsed object.
 * @param error Pointer to a sol_error to store any errors encountered.
 * @return A boolean indicating success or failure.
 */
bool sol_parse_object(sol_parser *p, sol_value *out, sol_error *error);

/**
 * @brief Decodes a string token.
 *
 * This function decodes a string token and stores the decoded string in the provided sol_string.
 *
 * @param token The token to decode.
 * @param out Pointer to the sol_string to store the decoded string.
 * @param error Pointer to a sol_error to store any errors encountered.
 * @return A boolean indicating success or failure.
 */
bool sol_decode_string(sol_token token, sol_string *out, sol_error *error);
