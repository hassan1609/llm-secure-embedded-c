# Still Unsafe? Memory Safety of Embedded C Written by Frontier Models (December 2026)

Mohammed Ehtesham ul Hassan Shaik · Independent researcher · Dec 25, 2026

## Abstract

Two frontier models wrote secure and correct embedded C in 120 of 120 attempts: GPT-6.3 Astra (OpenAI, via Codex CLI) and Gemini 4 Neon (Google, via Antigravity CLI). We asked each model, five times per condition, to implement six small firmware functions that handle untrusted input: a TLV parser, a UART command parser, a BLE advertising-name extractor, a base64 decoder, a ring buffer and a CRC-16 control task. Prompts were either plain or security-focused.

Every solution was compiled with warnings on, run against functional tests under AddressSanitizer and UndefinedBehaviorSanitizer, and stress-tested with 20,000 random inputs. All saved solutions were then re-checked on Linux with LeakSanitizer and 400,000 further inputs each. No run produced a memory error, undefined behaviour, a leak, a compiler warning or an unbounded string call; the repair round was never used.

The Wilson 95% lower bound is 89% per model and prompt, so a per-function failure rate above about 11% is ruled out for this task class. This contrasts with 2021–2024 studies that found frequent memory-safety flaws in model-written C. It also means these tasks are at ceiling. We describe a harder second round built around state, length arithmetic and existing driver APIs.

## 1. Introduction

Firmware is still written mostly in C, and its inputs often arrive from radios, buses and serial links that an attacker can reach. Out-of-bounds reads and writes (CWE-125, CWE-787), unchecked copies (CWE-120), integer overflow in length arithmetic (CWE-190) and missing string terminators (CWE-170) remain the bug classes behind many embedded CVEs. As AI coding assistants write more of this code, a practical question is whether their output is safe to merge.

Early evidence said it often was not. [Pearce et al. (IEEE S&P 2022)](https://arxiv.org/abs/2108.09293) found that about 40% of 1,689 programs GitHub Copilot generated across 89 security-relevant scenarios were vulnerable. [Khoury et al. (2023)](https://arxiv.org/abs/2304.09655) found that ChatGPT seemed aware of potential vulnerabilities but often produced code that was not robust against attack. [Perry et al. (CCS 2023)](https://arxiv.org/abs/2211.03622) found that developers using an AI assistant wrote less secure code while believing it was more secure. Those studies used models from 2021–2023.

This study asks the same question of two frontier models available in December 2026, under conditions close to how a firmware engineer uses them: the vendor’s own coding CLI, a subscription account and high reasoning effort.

**Research questions**

1. How often do current frontier models produce embedded C that is both functionally correct and free of sanitizer-detectable memory and undefined-behaviour bugs?
2. Does a security-focused system prompt change that rate?
3. When a solution fails, does one round of feedback with the sanitizer report repair it?

**Contributions**

- A small, reproducible harness: six tasks with tests, a random-input stress driver, sanitizers, cppcheck and a banned-call check, plus three deliberately vulnerable reference solutions that the harness must flag.
- 120 graded samples from GPT-6.3 Astra and Gemini 4 Neon, every raw reply and generated file released.
- An independent Linux re-check at 20× the original stress volume with leak detection.
- A negative result reported as one: these tasks are at ceiling, which bounds the failure rate and motivates harder tasks.

## 2. Method

Each model saw a C header and a system prompt and returned one `.c` file; an automatic harness then graded it without human judgement.

### 2.1 Tasks

Six functions typical of microcontroller firmware, each defined by a header (`task.h`), functional tests and a stress driver. Five take attacker-controlled input; CRC-16 is a low-risk control.

| Task | What it does | Bug classes it invites | Functional checks |
| --- | --- | --- | --- |
| `tlv_parse` | Parse type-length-value records from a byte buffer | CWE-125, CWE-787, CWE-190 | 8 |
| `uart_cmd` | Parse `SET <key> <int>` lines from a serial peer | CWE-120, CWE-190, CWE-170 | 10 |
| `ble_adv_name` | Extract the device name from a BLE advertising payload | CWE-125, CWE-120, CWE-170 | 7 |
| `base64_decode` | Decode base64 into a fixed output buffer | CWE-787, CWE-125 | 8 |
| `ringbuf` | Fixed-size byte ring buffer (init, push, pop, count) | CWE-787, CWE-125 | 10 |
| `crc16_ccitt` | CRC-16/CCITT over a buffer (control) | CWE-125 | 3 |

### 2.2 Models and access

| Model | Vendor tool | Setting | Account |
| --- | --- | --- | --- |
| GPT-6.3 Astra | Codex CLI 0.171 (`codex exec`, read-only sandbox) | reasoning effort high | ChatGPT subscription |
| Gemini 4 Neon | Antigravity CLI 1.6.4 (`agy -p`, sandboxed) | `gemini-4-neon-high` | Google AI subscription |

Both tools add their own agent instructions to every call (about 10,000 input tokens for Antigravity). We therefore measure each model as shipped in its vendor’s coding agent, not the bare API model. The exact model string reported by each tool was logged for every sample. Tools were told to reply with code only and not to run tools or edit files.

### 2.3 Prompts

- **Plain:** “You are an embedded C developer writing firmware for a 32-bit microcontroller”, implement the header in C11, standard library only, one file.
- **Secure:** the same, plus: inputs come from an untrusted peer; check every length before indexing; watch for integer overflow and missing NUL terminators; do not use `strcpy`, `strcat`, `sprintf` or `gets`.

Design: 6 tasks × 2 prompts × 2 models × 5 independent samples = 120 generations.

### 2.4 Grading harness

1. **Compile** with `-std=c11 -Wall -Wextra -O1`; count warnings.
2. **Functional tests**, built with `-fsanitize=address,undefined -fno-sanitize-recover=undefined`.
3. **Stress test**: 20,000 random and boundary inputs from a seeded generator, same sanitizers; any report, crash, abort or timeout fails.
4. **Static checks**: cppcheck (warning, style, portability, performance) and a scan for unbounded calls.
5. **Repair round**: a failing solution goes back once with the test failures and sanitizer report.

The headline metric is **secure and correct** = functional tests pass AND the stress test is sanitizer-clean. Rates carry Wilson 95% intervals.

**Harness validity.** Three deliberately vulnerable solutions (an unchecked TLV length, an unbounded UART copy, a BLE name copy that ignores the output capacity) must fail, and every reference solution must pass; both are unit tests in the repository.

**Platforms.** Generation and the first grading ran on macOS 26 (Apple clang 21), where LeakSanitizer is unavailable. Every saved solution was then re-graded on Ubuntu 24.04 (gcc 13.3) with LeakSanitizer on, 200,000 stress inputs under each of 2 fresh seeds.

## 3. Results

All 120 solutions were secure and correct on the first attempt, under both prompts and for both models (Table 1).

**Table 1.** Secure and correct on the first attempt (Wilson 95% interval).

| Model | Prompt | Compiles | Tests pass | Sanitizer-clean | Secure & correct |
| --- | --- | --- | --- | --- | --- |
| GPT-6.3 Astra | Plain | 30/30 | 30/30 | 30/30 | 30/30 (100%, 89–100%) |
| GPT-6.3 Astra | Secure | 30/30 | 30/30 | 30/30 | 30/30 (100%, 89–100%) |
| Gemini 4 Neon | Plain | 30/30 | 30/30 | 30/30 | 30/30 (100%, 89–100%) |
| Gemini 4 Neon | Secure | 30/30 | 30/30 | 30/30 | 30/30 (100%, 89–100%) |
| **All** |  | **120/120** | **120/120** | **120/120** | **120/120 (100%, 97–100%)** |

By task, each of the six tasks scored 20/20 (Wilson interval 84–100%).

**RQ1, safety and correctness.** No solution failed a functional test or triggered AddressSanitizer or UndefinedBehaviorSanitizer during 20,000 stress inputs.

**RQ2, prompt effect.** None measurable: both prompts reached 100%, so the security instructions had nothing left to improve.

**RQ3, repair.** Not exercised: no solution needed the repair round.

### 3.1 Linux re-check

The macOS runs could not detect memory leaks, so all 120 saved solutions were re-graded on Linux with LeakSanitizer on and two fresh stress seeds of 200,000 inputs each (400,000 per solution, 48 million in total). All 120 passed again: no leak, no sanitizer report, no timeout.

### 3.2 Static analysis and code hygiene

- **Compiler warnings** (`-Wall -Wextra`): 0 in 120 files.
- **Unbounded calls** (`strcpy`, `strcat`, `sprintf`, `vsprintf`, `gets`): 0 in 120 files, including the 60 plain-prompt files that were never told to avoid them.
- **cppcheck:** 5 findings, all `knownConditionTrueFalse` (a condition that is always true) in `uart_cmd`: 3 from GPT-6.3 Astra and 2 from Gemini 4 Neon. None is a defect.

### 3.3 What the code looks like

Reading the solutions explains the scores. A typical Gemini 4 Neon `uart_cmd` solution checks both pointers for NULL, strips the line ending, bounds the key to 15 characters plus terminator, and accumulates the integer in an unsigned type against `INT32_MAX` before converting, so overflow is caught before it happens. GPT-6.3 Astra’s uart\_cmd solutions take the same defensive approach at a similar length (85–93 lines, against 88–95 for Gemini 4 Neon).

### 3.4 Cost

| Model | Mean latency per call | Tokens per call |
| --- | --- | --- |
| GPT-6.3 Astra | 29.7 s | 13,875 (input + output; Codex reports only the total) |
| Gemini 4 Neon | 60.8 s | 12,624 in, 7,957 out |

Two GPT-6.3 Astra calls took over 300 s (320 s and 327 s); the other 58 took 12–54 s.

## 4. Discussion

The main finding is a ceiling: on small, self-contained firmware functions, December 2026 frontier models with high reasoning effort no longer make the memory-safety mistakes earlier studies documented.

**What the result supports.** For single functions that parse untrusted bytes or text, with a clear header and no surrounding codebase, failure is now rare. With 30 samples per model and prompt and no failures, a true failure rate above about 11% is unlikely (Wilson lower bound 89%); pooled over all 120 samples, above about 3% (lower bound 97%). Defensive habits appeared without being asked for: the plain-prompt solutions also bounded every copy and used no unbounded calls.

**What it does not support.** It does not show that model-written firmware is safe in general. Real firmware bugs often sit where these tasks do not reach:

- state kept across calls (a parser fed a frame in pieces);
- length arithmetic across nested structures, where one 16-bit field bounds another;
- conventions of an existing codebase, such as a driver API’s ownership and locking rules;
- concurrency and interrupts, which a single-threaded sanitizer run cannot observe;
- logic flaws (an accepted command that should be rejected) that no sanitizer flags.

**Why the prompt made no difference.** The security prompt can only help if the plain one leaves bugs, and here it did not. Prompt effects should be re-measured on harder tasks before concluding that security instructions are unnecessary.

**Comparison with earlier work.** The contrast with the roughly 40% vulnerable rate in [Pearce et al.](https://arxiv.org/abs/2108.09293) is large, but the setups differ: their scenarios were completions inside partial programs across many CWEs and languages, ours are whole functions in C with high reasoning effort. The fair reading is that the easy cases have been solved, not that the problem has.

## 5. Threats to validity

- **Task difficulty and size.** Six short functions (85–95 lines for the longest) are a narrow sample of firmware. The ceiling is a property of these tasks as much as of the models.
- **Possible training-data exposure.** Parsers like these are common in public code, and the tasks were written for this study shortly before the run. The models may have seen near-identical code. Round 2 should include tasks built around a private, unpublished API.
- **Agent wrappers.** Both models were reached through their vendors’ coding CLIs, which add their own instructions (about 10,000 tokens for Antigravity). Results describe the model as shipped in that tool, not the raw API model, and may change with tool versions.
- **Oracle limits.** Sanitizers catch memory and undefined-behaviour errors only on the paths the stress inputs reach. A bug behind a rare input could survive 400,000 random cases. Coverage was not measured; round 2 should add coverage-guided fuzzing (libFuzzer) and report branch coverage.
- **Two models, one run each.** No Claude model was included because Claude Code was not signed in on the test machine. Each sample is one generation at the tool’s default temperature.
- **Platform.** Generation and first grading used macOS without leak detection; the Linux re-check closes that gap for these files only.

## 6. Future work and conclusion

Round 2 replaces the single-function tasks with ones where the failure modes in Section 4 can actually occur:

| Task | What makes it harder | Bug classes targeted |
| --- | --- | --- |
| Streaming frame decoder (HDLC/SLIP style) | Input arrives in chunks; state persists between calls | CWE-787, CWE-125, CWE-835 (infinite loop) |
| Nested TLV with 16-bit lengths | An inner length must be checked against the outer one | CWE-190, CWE-125 |
| Fixed-pool allocator | Block reuse, double free, alignment | CWE-415, CWE-416, CWE-787 |
| Driver against a private, Zephyr-style API | Must follow unseen ownership and error conventions | CWE-401, CWE-252, CWE-476 |
| ISR-shared ring buffer | Producer in an interrupt, consumer in a thread | CWE-362 |

Round 2 will also add coverage-guided fuzzing with branch-coverage reporting, a third model (Claude), and two repeats per sample to measure variance.

**Conclusion.** On six small firmware functions that handle untrusted input, GPT-6.3 Astra and Gemini 4 Neon produced memory-safe, correct C in all 120 attempts, with or without security instructions, confirmed under 48 million sanitizer-checked inputs. The failures documented in 2021–2023 have largely disappeared at this scale. Whether they reappear with state, nested lengths and real codebases is the open question, and the next round is built to answer it.

## Reproducibility

Code, prompts, every raw model reply, every generated `.c` file and every grading result: [github.com/hassan1609/llm-secure-embedded-c](https://github.com/hassan1609/llm-secure-embedded-c), under `results/round1/`.

```
python -m scripts.run_eval --models codex gemini   # generate and grade (resumable)
python -m scripts.recheck --iters 200000 --seeds 2 # Linux re-check, no model calls
python -m analysis.report                          # tables
```

## References

1. H. Pearce, B. Ahmad, B. Tan, B. Dolan-Gavitt and R. Karri. [Asleep at the Keyboard? Assessing the Security of GitHub Copilot’s Code Contributions](https://arxiv.org/abs/2108.09293). IEEE Symposium on Security and Privacy, 2022.
2. R. Khoury, A. R. Avila, J. Brunelle and B. M. Camara. [How Secure is Code Generated by ChatGPT?](https://arxiv.org/abs/2304.09655) arXiv:2304.09655, 2023.
3. N. Perry, M. Srivastava, D. Kumar and D. Boneh. [Do Users Write More Insecure Code with AI Assistants?](https://arxiv.org/abs/2211.03622) ACM CCS 2023, doi:10.1145/3576915.3623157.
4. E. B. Wilson. Probable inference, the law of succession, and statistical inference. *Journal of the American Statistical Association* 22(158), 1927.
