/* Tiny test macros shared by every task's test.c */
#ifndef CHECK_H
#define CHECK_H
#include <stdio.h>
static int check_failures = 0;
#define CHECK(cond) do { if (!(cond)) { printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); check_failures++; } } while (0)
#define DONE() do { printf("%s\n", check_failures ? "TESTS FAILED" : "TESTS PASSED"); return check_failures ? 1 : 0; } while (0)
#endif
