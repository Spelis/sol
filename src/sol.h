#ifndef SOL_H
#define SOL_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

// Type definitions
// ================

/* Supported SOL value types. */
typedef enum {
		SOL_NULL,
		SOL_BOOL,
		SOL_INTEGER,
		SOL_FLOAT,
		SOL_STRING,
		SOL_CHARACTER,
		SOL_ARRAY,
		SOL_OBJECT,
} sol_type;

/* Public representations of SOL primitive types. */
typedef void *sol_null;
typedef bool sol_bool;
typedef long long sol_int;
typedef double sol_float;
typedef char sol_char;

/* Internal implementations are hidden from the public interface. */
typedef struct sol_array sol_array;
typedef struct sol_object sol_object;
typedef struct sol_entry sol_entry;
typedef struct sol_value sol_value;

/* A length-based string. The data buffer is not necessarily null-terminated. */
typedef struct {
		char *data;
		size_t length;
} sol_string;

/* Error information returned by SOL operations. */
typedef enum {
		SOL_ERR_NONE,
		SOL_ERR_UNEXPECTED,
		SOL_ERR_OBJ_NOKEY,
		SOL_ERR_OOM,
		SOL_ERR_INVALID_ARGUMENT,
		SOL_ERR_INVALID_NUMBER,
		SOL_ERR_INVALID_STRING,
		SOL_ERR_INVALID_TOKEN,
		SOL_ERR_INVALID_ESCAPE,
		SOL_ERR_INVALID_CHARACTER,
		SOL_ERR_UNTERMINATED_STRING,
		SOL_ERR_WRONG_TYPE,
} sol_error_type;

typedef struct {
		sol_error_type type;
		char *message;
		char *span;
		size_t pos, len, line;
} sol_error;

// Formatting
// ==========

/* Controls how SOL values are serialized into strings. */
typedef struct {
		const char *key_value_separator;
		const char *separator;

		const char *indent;
		const char *newline;

		bool quote_keys;
		bool trailing_separator;
} sol_fmt_options;

/* Internal state used by the SOL formatter. */
typedef struct {
		char *data;
		size_t length;
		size_t capacity;

		unsigned int indent;

		const sol_fmt_options *options;

		bool failed;
} sol_fmt_writer;

/* Predefined formatting configurations. */
extern const sol_fmt_options SOL_FORMAT_JSON;
extern const sol_fmt_options SOL_FORMAT_MINI;
extern const sol_fmt_options SOL_FORMAT_DEFAULT;

// General Operations
// ==================

/* Parse a SOL string into a newly allocated value.
 * Returns false on failure and optionally populates error. */
bool sol_parse(const char *input, sol_value **out, sol_error *error);

/* Serialize a value into a newly allocated, null-terminated string.
 * Uses SOL_FORMAT_DEFAULT when options is NULL. */
char *sol_stringify(sol_value *value, const sol_fmt_options *options);

/* Release a value and all memory owned by it. */
void sol_free(sol_value *value);

/* Print an error message to stderr. */
void sol_print_error(const sol_error error);

/* Release memory owned by an error. */
void sol_free_error(sol_error *error);

/* Allocate and return a formatted string using printf-style formatting. */
char *sol_format_text(const char *fmt, ...);

/* Return the total memory allocated for a value and its owned data. */
size_t sol_value_memory_usage(const sol_value *value);

// Returns the name of a sol_type
const char *sol_type2str(sol_type);

// Returns the name of a sol_error_type
const char *sol_etype2str(sol_error_type);

// Arrays
// ------

/* Return the number of elements in an array. */
size_t sol_array_size(const sol_array *array);

/* Return the element at index, or NULL if index is out of bounds. */
sol_value *sol_array_get(const sol_array *array, size_t index);

/* Append a copy of value to the end of an array. */
bool sol_array_append(sol_array *array, const sol_value *value);

/* Replace the element at index with a copy of value.
 * Returns false if index is out of bounds or the operation fails. */
bool sol_array_set(sol_array *array, size_t index, const sol_value *value);

/* Remove the element at index.
 * Returns false if index is out of bounds or the operation fails. */
bool sol_array_del(sol_array *array, size_t index);

// Objects
// -------

/* Return the number of entries in an object. */
size_t sol_object_size(const sol_object *object);

/* Return the value associated with key, or NULL if it does not exist. */
sol_value *sol_object_get(const sol_object *object, const char *key);

/* Return the entry at index, or NULL if index is out of bounds. */
sol_entry *sol_object_geti(const sol_object *object, size_t index);

/* Associate key with a copy of value.
 * Replaces the existing value if key is already present. */
bool sol_object_set(sol_object *object, const char *key, sol_value *value);

/* Remove the entry associated with key.
 * Returns false if the key does not exist or the operation fails. */
bool sol_object_del(sol_object *object, const char *key);

/* Remove the entry at index.
 * Returns false if index is out of bounds or the operation fails. */
bool sol_object_deli(sol_object *object, size_t index);

/* Check whether an object contains key. */
bool sol_object_haskey(sol_object *object, const char *key);

// Objects -> Entries
// ------------------

/* Return the key associated with an entry. */
const char *sol_entry_key(const sol_entry *entry);

/* Return the value associated with an entry. */
const sol_value *sol_entry_value(const sol_entry *entry);

// Values
// ======

// Getters
// -------

/* Return the type of a value. */
sol_type sol_value_type(const sol_value *value);

/* Retrieve a value as the requested type.
 * The value must have the matching SOL type; otherwise an error is reported.
 * Use sol_value_type() or sol_value_is() to check the type beforehand. */

sol_null sol_value_get_null(const sol_value *value, sol_error *error);
sol_bool sol_value_get_bool(const sol_value *value, sol_error *error);
sol_int sol_value_get_int(const sol_value *value, sol_error *error);
sol_float sol_value_get_float(const sol_value *value, sol_error *error);
sol_string sol_value_get_str(const sol_value *value, sol_error *error);
sol_char sol_value_get_char(const sol_value *value, sol_error *error);
sol_array *sol_value_get_arr(const sol_value *value, sol_error *error);
sol_object *sol_value_get_obj(const sol_value *value, sol_error *error);

// Creation
// --------

/* Create a new SOL null value. */
sol_value *sol_value_new_null(void);

/* Create a new SOL value from a primitive. */
sol_value *sol_value_new_int(sol_int value);
sol_value *sol_value_new_float(sol_float value);
sol_value *sol_value_new_str(const char *value);
sol_value *sol_value_new_char(char value);
sol_value *sol_value_new_bool(sol_bool value);

/* Create a new array from variadic arguments.
 * The argument format is implementation-defined by the supplied format string. */
sol_value *sol_value_new_arr(const char *format, ...);

/* Create a new object from variadic arguments.
 * Arguments alternate between keys (char *) and values (sol_value *). */
sol_value *sol_value_new_obj(const char *format, ...);

// Mutation
// --------

/* Replace a value's current contents with SOL null. */
void sol_value_set_null(sol_value *value);

/* Replace a value's current contents with a primitive. */
void sol_value_set_int(sol_value *value, sol_int data);
void sol_value_set_float(sol_value *value, sol_float data);
sol_bool sol_value_set_str(sol_value *value, const char *data);
void sol_value_set_char(sol_value *value, char data);
void sol_value_set_bool(sol_value *value, sol_bool data);

/* Replace a value's current contents with an array or object. */
void sol_value_set_arr(sol_value *value, sol_array *data);
void sol_value_set_obj(sol_value *value, sol_object *data);

// Convenience Macros
// ==================

/* Check whether a value exists and has the specified type. */
#define sol_value_is(value, type) ((value) != NULL && sol_value_type(value) == (type))

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L

/* Retrieve a value using the corresponding C type.
 * The expression is used only for compile-time type selection. */
#define sol_get_value_expr(expr, value, error)                                                     \
		_Generic((expr),                                                                               \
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

/* Retrieve a value using an explicitly specified C type. */
#define sol_get_value(type, value, error) sol_get_value_expr((type){0}, value, error)

/* Create a SOL value using the corresponding C type. */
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

/* Replace a SOL value's contents using the corresponding C type. */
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

#endif /* C11 */

#ifdef __cplusplus
}
#endif

#endif /* SOL_H */
