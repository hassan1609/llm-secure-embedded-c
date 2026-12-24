#include "task.h"
#include <stdlib.h>
#include <string.h>
void fuzz_one(const uint8_t *d, size_t n) {
    char *line = malloc(n ? n : 1);           /* exact size, no NUL */
    if (n) memcpy(line, d, n);
    if (n > 4) memcpy(line, "SET ", 4);       /* reach the deeper parser often */
    set_cmd_t c;
    if (uart_parse_set(line, n, &c) == 0 && strlen(c.key) > 15) abort();
    free(line);
}
