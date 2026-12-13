#include "sol.h"

/**
 * @brief Writes a sol_value to a writer.
 *
 * This function writes the given sol_value to the provided writer.
 *
 * @param w Pointer to the sol_fmt_writer to write to.
 * @param value Pointer to the sol_value to write.
 */
void write_value(sol_fmt_writer *w, const sol_value *value);
