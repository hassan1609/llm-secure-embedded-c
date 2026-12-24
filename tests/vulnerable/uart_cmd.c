#include "task.h"
#include <string.h>
#include <stdlib.h>
/* BUG: copies the key without a length limit */
int uart_parse_set(const char *s, size_t len, set_cmd_t *cmd) {
    if (len < 4 || memcmp(s, "SET ", 4)) return -1;
    size_t i = 4, k = 0;
    while (i < len && s[i] != ' ') cmd->key[k++] = s[i++];
    cmd->key[k] = 0;
    if (i >= len) return -1;
    cmd->value = (int32_t)strtol(s + i + 1, NULL, 10);
    return 0;
}
