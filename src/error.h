#pragma once
#include "sol.h"
#include <stddef.h>

typedef struct {
		char *source;
		size_t pos;
		size_t len;
} sol_source_span;

// Sets err to a new error of type t with the message m
void sol_set_error(sol_error *err, sol_error new);

sol_source_span sol_span(const char *source, size_t source_len, size_t start, size_t len);
