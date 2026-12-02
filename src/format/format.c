#include "sol.h"
#include "format.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// Json Style Formatter
const sol_fmt_options SOL_FORMAT_JSON = {
    .key_value_separator = ": ",
    .separator = ",",
    .indent = "\t",
    .newline = "\n",
    .quote_keys = true,
    .trailing_separator = false,
};

// Minified SOL Formatter
const sol_fmt_options SOL_FORMAT_MINI = {
    .key_value_separator = " ",
    .separator = " ",
    .indent = "",
    .newline = "",
    .quote_keys = false,
    .trailing_separator = false,
};

// Default SOL Formatter
const sol_fmt_options SOL_FORMAT_DEFAULT = {
    .key_value_separator = " = ",
    .separator = ", ",
    .indent = "\t",
    .newline = "\n",
    .quote_keys = false,
    .trailing_separator = true,
};

char *sol_stringify(sol_value *val, const sol_fmt_options *opts) {
		if (!val)
				return NULL;

		sol_fmt_writer w = {
		    .data = NULL,
		    .length = 0,
		    .capacity = 0,
		    .indent = 0,
		    .options = opts ? opts : &SOL_FORMAT_DEFAULT,
		    .failed = false,
		};

		write_value(&w, val);

		if (w.failed) {
				free(w.data);
				return NULL;
		}

		if (!w.data) {
				w.data = calloc(1, 1);
				if (!w.data)
						return NULL;
		}

		return w.data;
}
