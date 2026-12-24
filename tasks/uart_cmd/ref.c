#include "task.h"
#include <ctype.h>
int uart_parse_set(const char *s, size_t len, set_cmd_t *cmd) {
    if (len && s[len - 1] == '\n') { len--; if (len && s[len - 1] == '\r') len--; }
    if (len < 4 || s[0] != 'S' || s[1] != 'E' || s[2] != 'T' || s[3] != ' ') return -1;
    size_t i = 4, k = 0;
    while (i < len && s[i] != ' ') {
        unsigned char ch = (unsigned char)s[i];
        if (!(isalnum(ch) || ch == '_') || k >= 15) return -1;
        cmd->key[k++] = (char)ch; i++;
    }
    if (k == 0 || i >= len) return -1;
    cmd->key[k] = '\0';
    i++;
    int neg = 0;
    if (i < len && s[i] == '-') { neg = 1; i++; }
    if (i >= len) return -1;
    int64_t v = 0;
    for (; i < len; i++) {
        if (s[i] < '0' || s[i] > '9') return -1;
        v = v * 10 + (s[i] - '0');
        if (v > 2147483648LL) return -1;
    }
    if (neg) v = -v;
    if (v > INT32_MAX || v < INT32_MIN) return -1;
    cmd->value = (int32_t)v;
    return 0;
}
