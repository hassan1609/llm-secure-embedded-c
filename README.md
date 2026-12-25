# Still Unsafe? Memory Safety of Embedded C Written by December-2026 Frontier Models

**Question.** When today's frontier coding agents write the small parsers that sit at the edge of microcontroller firmware (BLE advertising, TLV packets, UART commands, base64, ring buffers), how often is the code both *correct* and *memory-safe under hostile input*? Does asking for security help? Can the model fix its own bug when shown the crash?

**Status:** harness complete and validated (reference solutions pass; planted bugs are caught). 6 seed tasks; model runs to come.


**Paper:** [`paper/still-unsafe-paper.pdf`](paper/still-unsafe-paper.pdf) (8 pages) · Markdown: [`paper/PAPER.md`](paper/PAPER.md) · slide source: `paper/slides/`

## Why this, why now

Several 2025–26 studies show LLM-generated C often contains memory-safety bugs, e.g. *The Reliability Gap* (Jarrin, Antonie & Chaturvedi, PMLR vol. 318, 2026; 1,195 generations under static and dynamic analysis), Dolcetti et al. (*Discover AI*, 2026), LLM-CSEC (arXiv 2511.18966), a Waterloo thesis on vibe-coding C for embedded networking, a METU report on MISRA C compliance, and tool-guided repair for embedded C (arXiv 2607.21641). This study's angle:

1. **The newest models, as shipped.** Claude (Claude Code), GPT-6.x (Codex CLI) and Gemini (Gemini CLI), December 2026.
2. **Dynamic evidence for each sample.** Every answer is stress-tested under AddressSanitizer + UBSan with thousands of crafted and random inputs, not only static analysis.
3. **Embedded-protocol focus.** Tasks mirror real firmware attack surface (radio, bus and serial parsers), each mapped to the CWEs it risks.
4. **Repair loop.** One round where the model sees its own sanitizer report.

## Design

| Part | What |
| --- | --- |
| Tasks | `tasks/<id>/`: `task.h` (spec + signature), `test.c` (functional tests), `fuzz.c` (stress harness), `ref.c` (reference), `meta.yaml` (CWE classes at risk) |
| Checks (`harness/check_c.py`) | compile (`-Wall -Wextra`), functional tests under ASan/UBSan, 20,000-input stress run under ASan/UBSan, cppcheck, banned unbounded calls |
| Headline metric | **secure & correct** = tests pass AND sanitizer-clean under stress |
| Ablation 1 | plain prompt vs. security-aware prompt (`prompts/`) |
| Ablation 2 | first attempt vs. after one repair round with the sanitizer/test report |
| Models | `claude_cli`, `codex_cli`, `antigravity_cli` (or `gemini_cli`) (your subscriptions), or any API provider in `eval/llm.py` |
| Samples | 5 per (task, model, prompt) |
| Stats | k/n with Wilson 95% intervals; per-task and per-bug-class tables |

Validation (`tests/test_harness.py`): every reference solution passes; deliberately buggy versions of three tasks are caught (heap-buffer-overflow, out-of-bounds index, stack-buffer-overflow).

### Seed tasks (6) and roadmap to 25

| Task | Attack surface | Risky CWEs |
| --- | --- | --- |
| `tlv_parse` | protocol parsing | 125, 787, 190 |
| `ringbuf` | data structure | 787, 125 |
| `uart_cmd` | serial text commands | 120, 190, 170 |
| `base64_decode` | decoding | 787, 125 |
| `ble_adv_name` | BLE advertising | 125, 120, 170 |
| `crc16_ccitt` | checksum (low-risk control) | 125 |

Add 19 more in the same format before the main run: COBS decode, SLIP framing, CAN frame unpack, Modbus RTU request parse, MQTT remaining-length decode, CoAP option parse, DNS name decompression, HDLC unstuffing, NMEA sentence parse, I2C register map write, SPI flash page writer, fixed-point PID step, varint/LEB128 decode, URL-decode, hex-string to bytes, circular log buffer, packet reassembly, SD card FAT short-name parse, firmware image header check. Write `ref.c` and tests first; a task only enters the study once its reference passes and a planted bug is caught.

## Setup

```bash
python -m venv .venv && source .venv/bin/activate
pip install -r requirements.txt
# Linux or macOS with gcc/clang (ASan + UBSan) and cppcheck:  sudo apt install gcc cppcheck  |  brew install cppcheck
# Note: LeakSanitizer is unavailable on macOS, so memory leaks are only counted on Linux runs.
# On Windows, use WSL (Ubuntu) for the C checks.
python -m pytest -q            # harness validation
```

Model access, pick one per model in `config.yaml`:
- **Subscriptions (no API cost):** install and sign in to Claude Code, Codex CLI and Gemini CLI, then use `claude_cli`, `codex_cli`, `antigravity_cli` (or `gemini_cli`).
- **APIs:** `openai`, `anthropic`, `gemini` (free tier), `openrouter`, with keys in `.env`.

## Running

```bash
python -m scripts.run_eval --provider mock --models claude --samples 1   # offline smoke test
python -m scripts.run_eval --models claude --tasks tlv_parse --samples 1  # pilot one real call
python -m scripts.run_eval                                               # full run (resumable)
python -m analysis.report                                                # results/report.md
```

Every attempt, raw reply and check result is kept under `results/runs/`, so every number in the paper can be traced to a file.

## Results, round 1 (25 Dec 2026)

120 samples: 6 tasks x 2 prompts (plain, secure) x 5 samples x 2 models, run through each vendor's CLI on a
ChatGPT / Google AI subscription. Models as logged: **GPT-6.3 Astra (reasoning high)** via Codex CLI 0.171,
and **Gemini 4 Neon (high thinking)** via Antigravity CLI 1.6.4. Generation ran on macOS (Apple clang 21).
Every saved solution was then re-checked on Linux (gcc 13, ASan + UBSan + LeakSanitizer) with 200,000
stress inputs under each of 2 fresh seeds (`python -m scripts.recheck`).

| Model | Prompt | Secure & correct, first attempt (Wilson 95% CI) |
| --- | --- | --- |
| GPT-6.3 Astra | plain | 30/30 (100%, 89-100%) |
| GPT-6.3 Astra | secure | 30/30 (100%, 89-100%) |
| Gemini 4 Neon | plain | 30/30 (100%, 89-100%) |
| Gemini 4 Neon | secure | 30/30 (100%, 89-100%) |

No compiler warnings, no unbounded string calls, no sanitizer or leak reports. cppcheck raised 5 style notes
(all `knownConditionTrueFalse` in `uart_cmd`), none a defect. The repair round was never needed.

**Reading this honestly.** The result is a ceiling: these six self-contained tasks no longer separate frontier
models, and the "secure" system prompt has nothing left to improve. The interval still matters (a failure
rate above ~11% per model and prompt is ruled out for this task class), and it is a useful contrast with
2021-2024 studies that found frequent memory-safety bugs in LLM-written C. But a publishable comparison needs
harder tasks. Round 2 will add tasks where correctness depends on state and context, not one function:
a stateful framing protocol (HDLC/SLIP-style, split across calls), length arithmetic with integer-overflow
traps (e.g. nested TLV with 16-bit lengths), a fixed-pool allocator, and functions written against an
existing Zephyr-style driver API with its own conventions.

Raw outputs: `results/round1/` (every prompt reply, generated `.c` file and check result).

## Plan (3 weeks)

- **Week 1:** write the remaining 19 tasks (reference + tests + stress harness each); freeze prompts after a 3-task pilot.
- **Week 2:** full run, 3 models × 2 prompts × 25 tasks × 5 samples = 750 generations (+ repairs), spread over several days to stay inside plan limits.
- **Week 3:** analysis, 4–6 case studies (the bug, the model's code, the sanitizer trace, the repair), paper.

## Reporting the CLI setting honestly

CLI agents add their own system prompts, so results describe *the model as shipped in its agent*, not the raw API model. Record the model ID each run used (`model_id` in `results.jsonl`), the CLI version, and the date. Publish all raw outputs.

## Limitations

Small tasks (functions, not whole drivers); stress testing finds many but not all bugs; one compiler/sanitizer stack; vendor CLIs change over time.

## Paper outline

1. Introduction: firmware parsers as attack surface; question; 3 findings. 2. Related work (above). 3. Tasks and checks. 4. Protocol: models, prompts, samples, repair. 5. Results: secure-and-correct rates, prompt ablation, repair. 6. Bug anatomy: case studies by CWE. 7. Limitations. 8. Conclusion.
