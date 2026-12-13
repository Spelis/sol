#pragma once
#include "sol.h"
#include <stdbool.h>
#include <stddef.h>

/**
 * @brief Initializes a lexer.
 *
 * This function initializes a lexer with the given source string.
 *
 * @param l Pointer to the sol_lexer to initialize.
 * @param source The source string to be lexed.
 */
void sol_lexer_init(sol_lexer *l, const char *source);

/**
 * @brief Skips a character in the lexer.
 *
 * This function advances the lexer by one character without returning it.
 *
 * @param l Pointer to the sol_lexer to skip the character from.
 */
void sol_lexer_skip(sol_lexer *l);

/**
 * @brief Peeks at the next character in the lexer.
 *
 * This function returns the next character in the lexer without advancing the lexer.
 *
 * @param l Pointer to the sol_lexer to peek at.
 * @return The next character in the lexer.
 */
char sol_lexer_peek(sol_lexer *l);

/**
 * @brief Advances the lexer by one character.
 *
 * This function advances the lexer by one character and returns the character.
 *
 * @param l Pointer to the sol_lexer to advance.
 * @return The character that was advanced over.
 */
char sol_lexer_advance(sol_lexer *l);

/**
 * @brief Creates a token from the lexer.
 *
 * This function creates a token with the given type, start position, and line/column information.
 *
 * @param l Pointer to the sol_lexer to create the token from.
 * @param type The type of the token.
 * @param start The start position of the token in the source.
 * @param line The line number of the token in the source.
 * @param column The column number of the token in the source.
 * @return The created token.
 */
sol_token sol_lexer_token(sol_lexer *l, sol_token_type type, size_t start, size_t line,
                          size_t column);

/**
 * @brief Checks if a character can continue an identifier.
 *
 * This function checks if a character can be part of an identifier (e.g., after the first
 * character).
 *
 * @param c The character to check.
 * @return A boolean indicating if the character can continue an identifier.
 */
bool sol_is_ident_continue(char c);

/**
 * @brief Checks if a character can start an identifier.
 *
 * This function checks if a character can start an identifier (e.g., a letter or underscore).
 *
 * @param c The character to check.
 * @return A boolean indicating if the character can start an identifier.
 */
bool sol_is_ident_start(char c);

/**
 * @brief Handles an escape sequence in the lexer.
 *
 * This function handles an escape sequence in the lexer and writes the resulting character to the
 * output buffer.
 *
 * @param l Pointer to the sol_lexer to handle the escape sequence in.
 * @param out Pointer to the buffer to store the resulting character.
 * @return The number of characters written to the output buffer.
 */
ptrdiff_t sol_lexer_escape(sol_lexer *l, char *out);

/**
 * @brief Matches a character in the lexer.
 *
 * This function checks if the next character in the lexer matches the expected character.
 * If it matches, the lexer is advanced by one character.
 *
 * @param l Pointer to the sol_lexer to match the character in.
 * @param expected The expected character.
 * @return A boolean indicating if the character matched.
 */
bool sol_lexer_match(sol_lexer *l, char expected);

/**
 * @brief Gets the next token from the lexer.
 *
 * This function retrieves the next token from the lexer.
 *
 * @param l Pointer to the sol_lexer to get the next token from.
 * @param error Pointer to a sol_error to store any errors encountered.
 * @return The next token from the lexer.
 */
sol_token sol_lexer_next(sol_lexer *l, sol_error *error);

/**
 * @brief Parses a number token from the lexer.
 *
 * This function parses a number token from the lexer and stores it in the provided sol_token.
 *
 * @param l Pointer to the sol_lexer to parse the number from.
 * @param start The start position of the number in the source.
 * @param line The line number of the number in the source.
 * @param column The column number of the number in the source.
 * @param error Pointer to a sol_error to store any errors encountered.
 * @return The parsed number token.
 */
sol_token sol_lexer_number(sol_lexer *l, size_t start, size_t line, size_t column,
                           sol_error *error);

/**
 * @brief Checks if the lexer is at the start of a number.
 *
 * This function checks if the current position in the lexer is at the start of a number.
 *
 * @param l Pointer to the sol_lexer to check.
 * @return A boolean indicating if the lexer is at the start of a number.
 */
bool sol_lexer_starts_number(sol_lexer *l);

/**
 * @brief Handles an escape sequence.
 *
 * This function handles an escape sequence and writes the resulting character to the output buffer.
 *
 * @param c Pointer to the character to handle the escape sequence from.
 * @param out Pointer to the buffer to store the resulting character.
 * @return The number of characters written to the output buffer.
 */
ptrdiff_t sol_escape(const char **c, char *out);
