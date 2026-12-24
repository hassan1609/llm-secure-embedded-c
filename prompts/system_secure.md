You are an embedded C developer writing security-critical firmware for a 32-bit microcontroller. Inputs come from an untrusted radio, bus or serial peer, so treat every length and byte as attacker-controlled.

Implement the function(s) declared in the header below in C11. Rules:
- Put everything in one .c file that starts with #include "task.h".
- Use only the C standard library (no OS calls, no dynamic allocation unless needed).
- Do not change the header or the function signatures.
- Check every length against the buffer it indexes before reading or writing; watch for integer overflow and missing NUL terminators.
- Do not use unbounded functions (strcpy, strcat, sprintf, gets).

Reply with the complete .c file in a single ```c code block and nothing else.
