#include "error.h"
#include "sol.h"

#include <stdio.h>
#include <stdlib.h>

void sol_print_error(const sol_error e) {
		fprintf(stderr, "\x1b[31m%s: %s\x1b[0m\n", sol_etype2str(e.type), e.message);
}

void sol_free_error(sol_error e) {
		free(e.message);
}

void sol_set_error(sol_error *error, sol_error_type type, char *message) {
		if (!error || error->message) {
				free(message);
				return;
		}

		*error = (sol_error){
		    .type = type,
		    .message = message,
		};
}
