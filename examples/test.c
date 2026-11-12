#include "sol.h"

#include <stdbool.h>
#include <stdio.h>

static int tests_passed = 0;
static int tests_failed = 0;

static void test_parse(const char *name, const char *source, bool expected) {
  sol_value *v = NULL;
  sol_error error = {0};

  bool success = sol_parse(source, &v, &error);

  printf("[%s] %s\n", success == expected ? "PASS" : "FAIL", name);

  if (success != expected) {
    printf("  Input: %s\n", source);
    printf("  Expected: %s\n", expected ? "success" : "failure");
    printf("  Got: %s\n", success ? "success" : "failure");

    if (error.message)
      sol_print_error(error);

    tests_failed++;
  } else {
    tests_passed++;

    if (!success && error.message) {
      sol_print_error(error);
    }
  }

  if (success)
    sol_free(v);

  if (error.message)
    sol_free_error(error);
}

int main(void) {
  puts("=== SOL Parser Tests ===\n");

  // Valid input
  puts("-- Valid input --");

  test_parse("Empty array", "[]", true);
  test_parse("Empty object", "{}", true);
  test_parse("String", "\"Hello, World!\"", true);
  test_parse("Integer", "12345", true);
  test_parse("Separeted Integer", "1_000_000", true);
  test_parse("Negative integer", "-12345", true);
  test_parse("Float", "3.14159", true);
  test_parse("Leading Decimal", ".123454321", true);
  test_parse("Leading Decimal", ".123454321", true);
  test_parse("Trailing Decimal", "1.", true);
  test_parse("Negative Leading Decimal", "-.123454321", true);
  test_parse("Scientific notation", "1.25e-10", true);
  test_parse("Hexadecimal", "0xFF", true);
  test_parse("Binary", "0b101010", true);
  test_parse("Octal", "0o755", true);
  test_parse("Negative Hexadecimal", "-0xFF", true);
  test_parse("Negative Binary", "-0b101010", true);
  test_parse("Negative Octal", "-0o755", true);
  test_parse("Boolean", "true", true);
  test_parse("Null", "null", true);
  test_parse("Character", "'!", true);
  test_parse("Escaped character", "'\\n", true);
  test_parse("Zero", "0", true);
  test_parse("Negative Zero", "-0", true);
  test_parse("Explicit Positive", "+123", true);

  // Nested structures
  puts("\n-- Nested structures --");

  test_parse("Simple array", "[1, 2, 3]", true);
  test_parse("Mixed array", "[1, \"Hello\", true, null]", true);
  test_parse("Nested array", "[[1, 2], [3, 4]]", true);
  test_parse("Simple object", "{name = \"SOL\", version = 1}", true);
  test_parse("Nested object", "{user = {name = \"Spelis\", active = true}}",
             true);
  test_parse("Array inside object", "{numbers = [1, 2, 3]}", true);
  test_parse("Object inside array", "[{id = 1}, {id = 2}]", true);

  // Invalid input
  puts("\n-- Invalid input --");

  test_parse("Unexpected identifier", "[World]", false);
  test_parse("Trailing token", "[]]", false);
  test_parse("Invalid number", "0x", false);
  test_parse("Weirdly Separeted number", "1__00_0___000", false);
  test_parse("Invalid binary digit", "0b102", false);
  test_parse("Invalid escape", "\"Hello\\q\"", false);
  test_parse("Unterminated string", "\"Hello", false);
  test_parse("Unterminated character", "'!'", false);
  test_parse("Invalid character", "'ab'", false);
  test_parse("Unclosed array", "[1, 2, 3", false);
  test_parse("Unclosed object", "{name = \"SOL\"", false);
  test_parse("Missing object key", "{= 123}", false);
  test_parse("Too Large Integer", "238773128739131231273619823", false);

  // Original test cases
  puts("\n-- Regression tests --");

  test_parse("Malformed string and array",
             "[\"Hello \", \" \"World\", '!' '\\n", false);
  test_parse("Extra closing bracket", "[]]", false);

  // Summary
  puts("\n=== Results ===");

  printf("Passed: %d\n", tests_passed);
  printf("Failed: %d\n", tests_failed);
  printf("Total:  %d\n", tests_passed + tests_failed);

  return tests_failed != 0;
}
