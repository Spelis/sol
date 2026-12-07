#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sol.h"

char *read_file(FILE *file) {
		if (!file)
				return NULL;

		size_t capacity = 4096;
		size_t length = 0;

		char *buffer = malloc(capacity);
		if (!buffer)
				return NULL;

		for (;;) {
				if (length + 1 >= capacity) {
						capacity *= 2;

						char *tmp = realloc(buffer, capacity);
						if (!tmp) {
								free(buffer);
								return NULL;
						}

						buffer = tmp;
				}

				size_t n = fread(buffer + length, 1, capacity - length - 1, file);
				length += n;

				if (n == 0) {
						if (ferror(file)) {
								free(buffer);
								return NULL;
						}

						break;
				}
		}

		buffer[length] = '\0';
		return buffer;
}

int main(int argc, char *argv[]) {
		sol_fmt_options opts;
		bool opts_set = false;

		for (int i = 0; i < argc; i++) {
				char *a = argv[i];

				if (strcmp(a, "-def") == 0) {
						opts = SOL_FORMAT_DEFAULT;
						opts_set = true;
				} else if (strcmp(a, "-mini") == 0) {
						opts = SOL_FORMAT_MINI;
						opts_set = true;
				} else if (strcmp(a, "-json") == 0) {
						opts = SOL_FORMAT_JSON;
						opts_set = true;
				}
		}

		if (!opts_set) {
				fprintf(stderr, "Use one of -def, -mini, -json\n");
				return 1;
		}

		char *source = read_file(stdin);

		if (!source) {
				printf("Missing source.\n");
				return 2;
		}

		sol_value *val = NULL;
		sol_error err;

		if (!sol_parse(source, &val, &err)) {
				sol_print_error(err);
				sol_free_error(&err);
				return 3;
		}

		char *fmt = sol_stringify(val, &opts);

		if (!fmt) {
				printf("Failed to stringify.\n");
				free(source);
				sol_free(val);
				return 4;
		}
		puts(fmt);

		free(fmt);
		free(source);
		sol_free(val);
		return 0;
}
