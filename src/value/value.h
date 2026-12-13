#include "sol.h"

/**
 * @brief Checks if a sol_value is of a specific type.
 *
 * This macro checks if the given sol_value is not NULL and if its type matches the specified type.
 *
 * @param value The sol_value to check.
 * @param type The type to check against.
 * @return A boolean indicating if the sol_value is of the specified type.
 */
#define sol_value_is(value, type) ((value) != NULL && sol_value_type(value) == (type))

/**
 * @brief Frees a sol_value and its associated resources.
 *
 * This function frees the memory allocated for a sol_value and its associated resources.
 *
 * @param value The sol_value to free.
 */
void sol_value_free(sol_value *value);

/**
 * @brief Frees a sol_value and its associated resources.
 *
 * This function is an alias for sol_value_free and frees the memory allocated for a sol_value and
 * its associated resources.
 *
 * @param value The sol_value to free.
 */
void sol_free(sol_value *value);

/**
 * @brief Duplicates a string.
 *
 * This function allocates memory for a duplicate of the given string and returns a pointer to the
 * new string.
 *
 * @param str The string to duplicate.
 * @return A pointer to the duplicated string.
 */
char *sol_strdup(const char *str);

/**
 * @brief Duplicates a string up to a specified length.
 *
 * This function allocates memory for a duplicate of the given string up to the specified length and
 * returns a pointer to the new string.
 *
 * @param str The string to duplicate.
 * @param n The maximum number of characters to duplicate.
 * @return A pointer to the duplicated string.
 */
char *sol_strndup(const char *str, size_t n);

/**
 * @brief Copies a sol_value from one to another.
 *
 * This function copies the contents of a source sol_value to a destination sol_value.
 *
 * @param dst The destination sol_value.
 * @param src The source sol_value.
 * @return A boolean indicating success or failure.
 */
bool sol_value_copy(sol_value *dst, const sol_value *src);

/**
 * @brief Appends a key-value pair to a sol_object.
 *
 * This function appends a key-value pair to a sol_object.
 *
 * @param object The sol_object to append to.
 * @param key The key for the new key-value pair.
 * @param value The value for the new key-value pair.
 * @return A boolean indicating success or failure.
 */
bool sol_object_append(sol_object *object, char *key, sol_value value);
