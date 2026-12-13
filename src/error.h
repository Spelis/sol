#pragma once
#include "sol.h"
#include <stddef.h>

/**
 * @brief View of source code during an error
 */
typedef struct {
		char *source; ///< Source string
		size_t pos;   ///< Where in the span to start putting ^
		size_t len;   ///< Amount of ^
} sol_source_span;

/**
 * @brief Set error information
 *
 * @param err Error object to set
 * @param new New error to set
 */
void sol_set_error(sol_error *err, sol_error new);

/**
 * @brief Create a source span
 *
 * @param source Source string
 * @param source_len Length of the source string
 * @param start Start of the span
 * @param len Length of the span
 * @return sol_source_span
 */
sol_source_span sol_span(const char *source, size_t source_len, size_t start, size_t len);
