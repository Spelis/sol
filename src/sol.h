#ifndef SOL_H
#define SOL_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

// ============================================================
// Types
// ============================================================

/**
 * @brief Represents the type of a SOL value.
 *
 * @details
 * Determines which member of the sol_value union
 * contains the actual value.
 */
typedef enum {
		/** Null value. */
		SOL_NULL,
		/** Boolean value. */
		SOL_BOOL,
		/** Signed integer value. */
		SOL_INTEGER,
		/** Floating-point value. */
		SOL_FLOAT,
		/** String value. */
		SOL_STRING,
		/** Character value. */
		SOL_CHARACTER,
		/** Array value. */
		SOL_ARRAY,
		/** Object value. */
		SOL_OBJECT,
} sol_type;

/** Alias for a void pointer */
typedef void *sol_null;
/** Alias for a boolean */
typedef bool sol_bool;
/** Alias for a long long signed integer */
typedef long long sol_int;
/** Alias for a double precision floating-point number */
typedef double sol_float;
/** Alias for a single character */
typedef char sol_char;

/** Opaque structure declaration for the SOL array type. */
typedef struct sol_array sol_array;
/** Opaque structure declaration for the SOL object type. */
typedef struct sol_object sol_object;
/** Opaque structure declaration for the SOL object entry type. */
typedef struct sol_entry sol_entry;
/** Opaque structure declaration for the SOL value type. */
typedef struct sol_value sol_value;

/**
 * @brief A string with length attached
 */
typedef struct {
		char *data;    ///< String data
		size_t length; ///< String length
} sol_string;

// ============================================================
// Errors
// ============================================================

/**
 * @brief Represents the kind of a SOL error.
 *
 * @see sol_etype2str
 */
typedef enum {
		SOL_ERR_NONE,                ///< Nothing went wrong
		SOL_ERR_UNEXPECTED,          ///< An unexpected token
		SOL_ERR_OBJ_NOKEY,           ///< Object has no key for it's value
		SOL_ERR_OOM,                 ///< Out of memory (allocation fail)
		SOL_ERR_INVALID_ARGUMENT,    ///< Invalid arguments to a function
		SOL_ERR_INVALID_NUMBER,      ///< Invalid number representation
		SOL_ERR_INVALID_STRING,      ///< Invalid string representation
		SOL_ERR_INVALID_TOKEN,       ///< Invalid token
		SOL_ERR_INVALID_ESCAPE,      ///< Invalid escape sequence
		SOL_ERR_INVALID_CHARACTER,   ///< Invalid character literal
		SOL_ERR_UNTERMINATED_STRING, ///< Unterminated string
		SOL_ERR_WRONG_TYPE,          ///< Tried to use the wrong accessor for a value
} sol_error_type;

/**
 * @brief The SOL error type.
 */
typedef struct {
		sol_error_type type; ///< What kind of error it is
		char *message;       ///< Description of what went wrong
		char *span;          ///< Approximate area of error
		size_t pos;          ///< Where in the span the error starts
		size_t len;          ///< How long the erroneous data is
		size_t line;         ///< What line of code the error is on
} sol_error;

/**
 * @brief Print a SOL error.
 *
 * @param error The error to print out
 *
 * @see sol_error
 */
void sol_print_error(const sol_error error);

/**
 * @brief Convert a SOL error to a string.
 *
 * @param error The error to convert
 *
 * @return A string representation of the error
 *
 * @see sol_error
 */
char *sol_error_to_string(const sol_error error);

/**
 * @brief Free a SOL error.
 *
 * @param error Address of the SOL error to free
 *
 * @see sol_error
 */
void sol_free_error(sol_error *error);

/**
 * @brief String representation of an error kind.
 *
 * @param type The kind of error
 *
 * @see sol_error_type
 * @return A constant name for the specified kind.
 */
const char *sol_etype2str(sol_error_type type);

// ============================================================
// Lexer
// ============================================================

/**
 * @brief Token types
 */
typedef enum {
		SOL_TOK_EOF,     ///< End of file
		SOL_TOK_ERROR,   ///< Something went wrong
		SOL_TOK_COMMENT, ///< Comment

		SOL_TOK_IDENT,     ///< Identifier
		SOL_TOK_STRING,    ///< String literal
		SOL_TOK_CHARACTER, ///< Character literal
		SOL_TOK_INTEGER,   ///< Integer literal
		SOL_TOK_FLOAT,     ///< Floating-point literal

		SOL_TOK_TRUE,         ///< Boolean true
		SOL_TOK_FALSE,        ///< Boolean false
		SOL_TOK_NULL,         ///< No value
		SOL_TOK_POS_INFINITY, ///< Infinite float
		SOL_TOK_NEG_INFINITY, ///< Negative infinite float
		SOL_TOK_NAN,          ///< NaN float

		SOL_TOK_LBRACE,   ///< {
		SOL_TOK_RBRACE,   ///< }
		SOL_TOK_LBRACKET, ///< [
		SOL_TOK_RBRACKET, ///< ]

		SOL_TOK_EQUAL, ///< = or :
		SOL_TOK_COMMA, ///< ,
} sol_token_type;

enum {
		SOL_COMMENT_LINE,      ///< //
		SOL_COMMENT_LINE_HASH, ///< #
		SOL_COMMENT_BLOCK,     ///< /* */
};

/**
 * @brief A token from the lexer
 */
typedef struct {
		sol_token_type type; ///< The type of token
		const char *start;   ///< Start of the token relative to the source
		size_t length;       ///< Length of the token

		size_t line;   ///< Token line number
		size_t column; ///< Token column

		union {
				char character;
				struct {
						sol_int value;
						unsigned int base;
				} integer;
				int comment_type; ///< Type of comment: line, block, or line with #
		} repr;               ///< Representation information
} sol_token;

/**
 * @brief The lexer type. Holds state for the lexer.
 */
typedef struct {
		const char *source; ///< Source code
		size_t offset;      ///< Current lexer position
		size_t len;         ///< Source length

		size_t line;   ///< Lexer line number
		size_t column; ///< Lexer column
} sol_lexer;

/**
 * @brief Initialize a lexer
 *
 * @param l The lexer object
 * @param source The source code to parse
 * @see sol_lexer_next
 */
void sol_lexer_init(sol_lexer *l, const char *source);

/**
 * @brief One token step
 *
 * @param l The lexer object
 * @param error Optional error
 *
 * @return The token we landed on
 */

sol_token sol_lexer_next(sol_lexer *l, sol_error *error);

/**
 * @brief Friendly name for a lexer token
 *
 * @param type The token type
 *
 * @return Pretty name of the token
 */
const char *sol_tok2str(sol_token_type type);

// ============================================================
// Formatting
// ============================================================

/**
 * @brief Formatting options for serialization
 * @see sol_stringify
 */
typedef struct {
		const char *key_value_separator; ///< Separator between key and value (object entry assignment)
		const char *separator;           ///< Separator between values inside an object or array

		const char *indent;  ///< String to use for indentation
		const char *newline; ///< String to use for newlines

		bool quote_keys; ///< To always put keys inside quotes (ignored if the key doesn't follow the
		                 ///< identifier rules)
		bool trailing_separator; ///< Whether to put a separator at the end of an object or array
} sol_fmt_options;

/**
 * @brief Writer for the formatter
 */
typedef struct {
		char *data;      ///< Buffer to write to
		size_t length;   ///< Current length of the buffer
		size_t capacity; ///< Allocated memory to the buffer

		unsigned int indent; ///< Current indentation level

		const sol_fmt_options *options; ///< Formatting options

		bool failed; ///< Did something go wrong?
} sol_fmt_writer;

extern const sol_fmt_options SOL_FORMAT_JSON;    ///< JSON compatibility
extern const sol_fmt_options SOL_FORMAT_MINI;    ///< SOL mini
extern const sol_fmt_options SOL_FORMAT_DEFAULT; ///< SOL standard

/**
 *
 * @brief Serializes a sol value into a string
 *
 * @param value The value to be serialized
 * @param options Configuration for serialization
 * @see sol_parse
 *
 * @return Serialized data
 */
char *sol_stringify(sol_value *value, const sol_fmt_options *options);

// ============================================================
// Parsing
// ============================================================

/**
 *
 * @brief Parse a string into a value
 * @note Heap allocated, must be freed.
 * @see sol_free
 *
 * @param source Null-terminated input string
 * @param out Pointer to the resulting value
 * @param error Optional error information.
 *
 * @return true on success, false on failure.
 */
bool sol_parse(const char *input, sol_value **out, sol_error *error);

/**
 *
 * @brief Free a sol value
 *
 * @param value Pointer to the value being freed.
 * @see sol_parse
 */
void sol_free(sol_value *value);

// ============================================================
// Values
// ============================================================

/**
 *
 * @brief Get a value's type
 *
 * @param value The value to inspect
 *
 * @return The appropriate sol_type, SOL_NULL if value is garbage
 */
sol_type sol_value_type(const sol_value *value);

/**
 * @brief Gets a null value from a sol_value.
 *
 * @param value The sol_value to get the null value from.
 * @param error Pointer to a sol_error to store any error information.
 * @return A sol_null value.
 */
sol_null sol_value_get_null(const sol_value *value, sol_error *error);

/**
 * @brief Gets a boolean value from a sol_value.
 *
 * @param value The sol_value to get the boolean value from.
 * @param error Pointer to a sol_error to store any error information.
 * @return A sol_bool value.
 */
sol_bool sol_value_get_bool(const sol_value *value, sol_error *error);

/**
 * @brief Gets an integer value from a sol_value.
 *
 * @param value The sol_value to get the integer value from.
 * @param error Pointer to a sol_error to store any error information.
 * @return A sol_int value.
 */
sol_int sol_value_get_int(const sol_value *value, sol_error *error);

/**
 * @brief Gets a float value from a sol_value.
 *
 * @param value The sol_value to get the float value from.
 * @param error Pointer to a sol_error to store any error information.
 * @return A sol_float value.
 */
sol_float sol_value_get_float(const sol_value *value, sol_error *error);

/**
 * @brief Gets a string value from a sol_value.
 *
 * @param value The sol_value to get the string value from.
 * @param error Pointer to a sol_error to store any error information.
 * @return A sol_string value.
 */
sol_string sol_value_get_str(const sol_value *value, sol_error *error);

/**
 * @brief Gets a character value from a sol_value.
 *
 * @param value The sol_value to get the character value from.
 * @param error Pointer to a sol_error to store any error information.
 * @return A sol_char value.
 */
sol_char sol_value_get_char(const sol_value *value, sol_error *error);

/**
 * @brief Gets an array value from a sol_value.
 *
 * @param value The sol_value to get the array value from.
 * @param error Pointer to a sol_error to store any error information.
 * @return A pointer to a sol_array.
 */
sol_array *sol_value_get_arr(const sol_value *value, sol_error *error);

/**
 * @brief Gets an object value from a sol_value.
 *
 * @param value The sol_value to get the object value from.
 * @param error Pointer to a sol_error to store any error information.
 * @return A pointer to a sol_object.
 */
sol_object *sol_value_get_obj(const sol_value *value, sol_error *error);

/**
 * @brief Creates a new sol_value with a null value.
 *
 * @return A pointer to the newly created sol_value.
 */
sol_value *sol_value_new_null(void);

/**
 * @brief Creates a new sol_value with an integer value.
 *
 * @param value The integer value to set in the sol_value.
 * @return A pointer to the newly created sol_value.
 */
sol_value *sol_value_new_int(sol_int value);

/**
 * @brief Creates a new sol_value with a float value.
 *
 * @param value The float value to set in the sol_value.
 * @return A pointer to the newly created sol_value.
 */
sol_value *sol_value_new_float(sol_float value);

/**
 * @brief Creates a new sol_value with a string value.
 *
 * @param value The string value to set in the sol_value.
 * @return A pointer to the newly created sol_value.
 */
sol_value *sol_value_new_str(const char *value);

/**
 * @brief Creates a new sol_value with a character value.
 *
 * @param value The character value to set in the sol_value.
 * @return A pointer to the newly created sol_value.
 */
sol_value *sol_value_new_char(char value);

/**
 * @brief Creates a new sol_value with a boolean value.
 *
 * @param value The boolean value to set in the sol_value.
 * @return A pointer to the newly created sol_value.
 */
sol_value *sol_value_new_bool(sol_bool value);

/**
 * @brief Creates a new sol_value with an array value.
 *
 * @param format The format string for the array.
 * @param ... Additional arguments based on the format string.
 * @return A pointer to the newly created sol_value.
 */
sol_value *sol_value_new_arr(const char *format, ...);

/**
 * @brief Creates a new sol_value with an object value.
 *
 * @param format The format string for the object.
 * @param ... Additional arguments based on the format string.
 * @return A pointer to the newly created sol_value.
 */
sol_value *sol_value_new_obj(const char *format, ...);

/**
 * @brief Sets a null value in a sol_value.
 *
 * @param value The sol_value to set the null value in.
 */
void sol_value_set_null(sol_value *value);

/**
 * @brief Sets an integer value in a sol_value.
 *
 * @param value The sol_value to set the integer value in.
 * @param data The integer value to set.
 */
void sol_value_set_int(sol_value *value, sol_int data);

/**
 * @brief Sets a float value in a sol_value.
 *
 * @param value The sol_value to set the float value in.
 * @param data The float value to set.
 */
void sol_value_set_float(sol_value *value, sol_float data);

/**
 * @brief Sets a string value in a sol_value.
 *
 * @param value The sol_value to set the string value in.
 * @param data The string value to set.
 * @return A boolean indicating success or failure.
 */
sol_bool sol_value_set_str(sol_value *value, const char *data);

/**
 * @brief Sets a character value in a sol_value.
 *
 * @param value The sol_value to set the character value in.
 * @param data The character value to set.
 */
void sol_value_set_char(sol_value *value, char data);

/**
 * @brief Sets a boolean value in a sol_value.
 *
 * @param value The sol_value to set the boolean value in.
 * @param data The boolean value to set.
 */
void sol_value_set_bool(sol_value *value, sol_bool data);

/**
 * @brief Sets an array value in a sol_value.
 *
 * @param value The sol_value to set the array value in.
 * @param data The array value to set.
 */
void sol_value_set_arr(sol_value *value, sol_array *data);

/**
 * @brief Sets an object value in a sol_value.
 *
 * @param value The sol_value to set the object value in.
 * @param data The object value to set.
 */
void sol_value_set_obj(sol_value *value, sol_object *data);

/**
 * @brief Checks if a sol_value is of a specific type.
 *
 * @param value The sol_value to check.
 * @param type The type to check against.
 * @return A boolean indicating if the sol_value is of the specified type.
 */
#define sol_value_is(value, type) ((value) != NULL && sol_value_type(value) == (type))

/**
 * @brief Gets a string representation of a sol_type.
 *
 * @param type The sol_type to get the string representation of.
 * @return A string representing the sol_type.
 */
const char *sol_type2str(sol_type);

// ============================================================
// Arrays
// ============================================================

/**
 * @brief Gets the size of an array.
 *
 * This function returns the number of elements in the given array.
 *
 * @param array Pointer to the sol_array to get the size of.
 * @return The size of the array.
 */
size_t sol_array_size(const sol_array *array);

/**
 * @brief Gets an element from an array by index.
 *
 * This function retrieves the element at the specified index in the array.
 *
 * @param array Pointer to the sol_array to get the element from.
 * @param index The index of the element to retrieve.
 * @return A pointer to the element at the specified index.
 */
sol_value *sol_array_get(const sol_array *array, size_t index);

/**
 * @brief Appends an element to an array.
 *
 * This function appends the given element to the end of the array.
 *
 * @param array Pointer to the sol_array to append to.
 * @param value Pointer to the sol_value to append.
 * @return A boolean indicating success or failure.
 */
bool sol_array_append(sol_array *array, const sol_value *value);

/**
 * @brief Sets an element in an array by index.
 *
 * This function sets the element at the specified index in the array to the given value.
 *
 * @param array Pointer to the sol_array to set the element in.
 * @param index The index of the element to set.
 * @param value Pointer to the sol_value to set.
 * @return A boolean indicating success or failure.
 */
bool sol_array_set(sol_array *array, size_t index, const sol_value *value);

/**
 * @brief Deletes an element from an array by index.
 *
 * This function removes the element at the specified index from the array.
 *
 * @param array Pointer to the sol_array to delete the element from.
 * @param index The index of the element to delete.
 * @return A boolean indicating success or failure.
 */
bool sol_array_del(sol_array *array, size_t index);

// ============================================================
// Objects
// ============================================================

/**
 * @brief Get the number of entries in an object
 * @param object The object to inspect
 * @return The number of entries
 */
size_t sol_object_size(const sol_object *object);

/**
 * @brief Get a value from an object
 *
 * @param object The object to inspect
 * @param key The key to look up
 *
 * @return The value, or NULL if the key is not found
 */
sol_value *sol_object_get(const sol_object *object, const char *key);

/**
 * @brief Get a value from an object by index
 *
 * @param object The object to inspect
 * @param index The index to look up
 *
 * @return The value, or NULL if the index is out of bounds
 */
sol_entry *sol_object_geti(const sol_object *object, size_t index);

/**
 * @brief Set a value in an object
 *
 * @param object The object to modify
 * @param key The key to set
 * @param value The value to set
 *
 * @return true on success, false on failure
 */
bool sol_object_set(sol_object *object, const char *key, sol_value *value);

/**
 * @brief Delete a key from an object
 *
 * @param object The object to modify
 * @param key The key to delete
 *
 * @return true on success, false on failure
 */
bool sol_object_del(sol_object *object, const char *key);

/**
 * @brief Delete an entry from an object by index
 *
 * @param object The object to modify
 * @param index The index to delete
 *
 * @return true on success, false on failure
 */
bool sol_object_deli(sol_object *object, size_t index);

/**
 * @brief Check if an object has a key
 *
 * @param object The object to inspect
 * @param key The key to look up
 *
 * @return true if the key exists, false otherwise
 */
bool sol_object_haskey(sol_object *object, const char *key);

/**
 * @brief Get the key of an entry
 *
 * @param entry The entry to inspect
 *
 * @return The key
 */
const char *sol_entry_key(const sol_entry *entry);

/**
 * @brief Get the value of an entry
 *
 * @param entry The entry to inspect
 *
 * @return The SOL value
 */
const sol_value *sol_entry_value(const sol_entry *entry);

// ============================================================
// Utilities
// ============================================================

/**
 * @brief Format a string with variable arguments
 *
 * @param fmt The format string
 * @param ... Arguments to the format string
 *
 * @return Formatted string
 */
char *sol_format_text(const char *fmt, ...);

/**
 * @brief Get the memory usage of a SOL value
 *
 * @param value The SOL value
 *
 * @return Memory usage in bytes
 */
size_t sol_value_memory_usage(const sol_value *value);

// ============================================================
// Convenience Macros (C11+ only)
// ============================================================

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L

/**
 * @brief Get a value from a SOL value
 *
 * @param type The type of the value
 * @param value The SOL value
 * @param error Optional error
 *
 * @return The value
 */
#define sol_get_value(type, value, error)                                                          \
		_Generic((type){0},                                                                            \
		    int: sol_value_get_int,                                                                    \
		    long: sol_value_get_int,                                                                   \
		    long long: sol_value_get_int,                                                              \
		    double: sol_value_get_float,                                                               \
		    float: sol_value_get_float,                                                                \
		    char *: sol_value_get_str,                                                                 \
		    const char *: sol_value_get_str,                                                           \
		    sol_string: sol_value_get_str,                                                             \
		    char: sol_value_get_char,                                                                  \
		    unsigned char: sol_value_get_char,                                                         \
		    bool: sol_value_get_bool,                                                                  \
		    sol_array *: sol_value_get_arr,                                                            \
		    sol_object *: sol_value_get_obj)(value, error)

/**
 * @brief Create a new SOL value
 *
 * @param type The type of the new value
 * @param ... Positional arguments.
 * @see sol_value_new_*
 *
 * @return A new SOL value. Heap allocated, must be freed.
 */
#define sol_new_value(type, ...)                                                                   \
		_Generic(((type){0}),                                                                          \
		    int: sol_value_new_int,                                                                    \
		    long: sol_value_new_int,                                                                   \
		    long long: sol_value_new_int,                                                              \
		    double: sol_value_new_float,                                                               \
		    float: sol_value_new_float,                                                                \
		    char *: sol_value_new_str,                                                                 \
		    const char *: sol_value_new_str,                                                           \
		    sol_string: sol_value_new_str,                                                             \
		    char: sol_value_new_char,                                                                  \
		    unsigned char: sol_value_new_char,                                                         \
		    bool: sol_value_new_bool,                                                                  \
		    sol_array *: sol_value_new_arr,                                                            \
		    sol_object *: sol_value_new_obj)(__VA_ARGS__)

/**
 * @brief Set a value in a SOL value
 *
 * @param type The type of the value
 * @param value The SOL value
 * @param ... Positional arguments.
 * @see sol_value_set_*
 *
 * @return true on success, false on failure
 */
#define sol_set_value(type, value, ...)                                                            \
		_Generic(((type){0}),                                                                          \
		    int: sol_value_set_int,                                                                    \
		    long: sol_value_set_int,                                                                   \
		    long long: sol_value_set_int,                                                              \
		    double: sol_value_set_float,                                                               \
		    float: sol_value_set_float,                                                                \
		    char *: sol_value_set_str,                                                                 \
		    const char *: sol_value_set_str,                                                           \
		    sol_string: sol_value_set_str,                                                             \
		    char: sol_value_set_char,                                                                  \
		    unsigned char: sol_value_set_char,                                                         \
		    sol_null: sol_value_set_null,                                                              \
		    bool: sol_value_set_bool,                                                                  \
		    sol_array *: sol_value_set_arr,                                                            \
		    sol_object *: sol_value_set_obj)(value, __VA_ARGS__)

#endif // C11

#ifdef __cplusplus
}
#endif

#endif
