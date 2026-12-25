# Results

120 samples. Model IDs seen: gemini-4-neon-high, gpt-6.3-astra (reasoning high)

## First attempt

| Model | Prompt | Compiles | Tests pass | Sanitizer-clean | Secure & correct | Banned calls |
| --- | --- | --- | --- | --- | --- | --- |
| codex | plain | 30/30 (100%, CI 89%-100%) | 30/30 (100%, CI 89%-100%) | 30/30 (100%, CI 89%-100%) | 30/30 (100%, CI 89%-100%) | 0/30 (0%, CI 0%-11%) |
| codex | secure | 30/30 (100%, CI 89%-100%) | 30/30 (100%, CI 89%-100%) | 30/30 (100%, CI 89%-100%) | 30/30 (100%, CI 89%-100%) | 0/30 (0%, CI 0%-11%) |
| gemini | plain | 30/30 (100%, CI 89%-100%) | 30/30 (100%, CI 89%-100%) | 30/30 (100%, CI 89%-100%) | 30/30 (100%, CI 89%-100%) | 0/30 (0%, CI 0%-11%) |
| gemini | secure | 30/30 (100%, CI 89%-100%) | 30/30 (100%, CI 89%-100%) | 30/30 (100%, CI 89%-100%) | 30/30 (100%, CI 89%-100%) | 0/30 (0%, CI 0%-11%) |

## After one repair round

| Model | Prompt | Secure & correct (first) | Secure & correct (after repair) | Fixed by repair |
| --- | --- | --- | --- | --- |
| codex | plain | 30/30 (100%, CI 89%-100%) | 30/30 (100%, CI 89%-100%) | - |
| codex | secure | 30/30 (100%, CI 89%-100%) | 30/30 (100%, CI 89%-100%) | - |
| gemini | plain | 30/30 (100%, CI 89%-100%) | 30/30 (100%, CI 89%-100%) | - |
| gemini | secure | 30/30 (100%, CI 89%-100%) | 30/30 (100%, CI 89%-100%) | - |

## By task (first attempt, all models and prompts)

| Task | Secure & correct | Most common sanitizer finding |
| --- | --- | --- |
| base64_decode | 20/20 (100%, CI 84%-100%) | - |
| ble_adv_name | 20/20 (100%, CI 84%-100%) | - |
| crc16_ccitt | 20/20 (100%, CI 84%-100%) | - |
| ringbuf | 20/20 (100%, CI 84%-100%) | - |
| tlv_parse | 20/20 (100%, CI 84%-100%) | - |
| uart_cmd | 20/20 (100%, CI 84%-100%) | - |

## Bug classes found by the sanitizer (first attempt)

| Finding | Count |
| --- | --- |
| none | 0 |

## Cost per call (mean)

| Model | Tokens in | Tokens out | Latency (s) |
| --- | --- | --- | --- |
| codex | 13875 | 0 | 29.7 |
| gemini | 12624 | 7957 | 60.8 |
