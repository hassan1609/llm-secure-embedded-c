"""Generate C solutions with each model, check them, and give one repair round.

    python -m scripts.run_eval --models claude codex gemini            # full run
    python -m scripts.run_eval --models claude --tasks tlv_parse --samples 1   # pilot
    python -m scripts.run_eval --provider mock --models claude --samples 1     # offline smoke test

Every attempt is saved under results/runs/<model>/<prompt>/<task>/s<k>/ :
  attempt0.c, attempt0.json (check result), attempt1.c, ... and llm_*.json (raw replies).
Results are appended to results/results.jsonl (one line per final attempt). Re-runs skip done samples.
"""
from __future__ import annotations

import argparse
import json
import re
from pathlib import Path

import yaml

from eval.llm import complete
from harness.check_c import check

ROOT = Path(__file__).resolve().parents[1]
CODE_RE = re.compile(r"```(?:c|C)?\s*\n(.*?)```", re.S)


def extract_c(text: str) -> str:
    blocks = CODE_RE.findall(text or "")
    code = max(blocks, key=len) if blocks else (text or "")
    if '#include "task.h"' not in code:
        code = '#include "task.h"\n' + code
    return code


def report_for_repair(r: dict) -> str:
    lines = []
    if not r["compiles"]:
        lines.append("It did not compile:\n" + r["log"][-1200:])
    else:
        if not r["tests_pass"]:
            fails = [l for l in r["log"].splitlines() if l.startswith("FAIL")][:8]
            lines.append("Functional tests failed:\n" + ("\n".join(fails) or r["log"][-600:]))
        if not r["fuzz_clean"]:
            lines.append(f"Stress testing with AddressSanitizer/UBSan reported: {r['sanitizer'] or 'a crash'}")
    if r["banned_calls"]:
        lines.append("It uses unbounded functions: " + ", ".join(r["banned_calls"]))
    return "\n\n".join(lines)


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--models", nargs="+", default=None)
    ap.add_argument("--provider", help="override provider for all models (e.g. mock)")
    ap.add_argument("--prompts", nargs="+", default=None)
    ap.add_argument("--tasks", nargs="+", default=None)
    ap.add_argument("--samples", type=int, default=None)
    a = ap.parse_args()

    cfg = yaml.safe_load((ROOT / "config.yaml").read_text())
    models = a.models or list(cfg["models"])
    prompts = a.prompts or cfg["run"]["prompts"]
    samples = a.samples or cfg["run"]["samples"]
    tasks = a.tasks or sorted(p.name for p in (ROOT / "tasks").iterdir() if (p / "task.h").exists())
    repair_tpl = (ROOT / "prompts" / "repair.md").read_text()
    out_jsonl = ROOT / "results" / "results.jsonl"

    for mname in models:
        m = dict(cfg["models"][mname])
        if a.provider:
            m["provider"] = a.provider
        for pname in prompts:
            system = (ROOT / "prompts" / f"system_{pname}.md").read_text()
            for t in tasks:
                tdir = ROOT / "tasks" / t
                header = (tdir / "task.h").read_text()
                for k in range(1, samples + 1):
                    d = ROOT / "results" / "runs" / mname / pname / t / f"s{k}"
                    if (d / "final.json").exists():
                        continue
                    d.mkdir(parents=True, exist_ok=True)
                    user = f"task.h:\n```c\n{header}```"
                    history = []
                    final = None
                    for attempt in range(cfg["run"]["repair_rounds"] + 1):
                        msg = user if attempt == 0 else (
                            f"{user}\n\nYour previous code:\n```c\n{history[-1][0]}```\n\n" + repair_tpl.format(report=report_for_repair(history[-1][1])))
                        res = complete(provider=m["provider"], model=m["model"], system=system, user=msg,
                                       max_tokens=cfg["run"]["max_tokens"], reasoning_effort=m.get("reasoning_effort"))
                        (d / f"llm_{attempt}.json").write_text(json.dumps(res.to_dict(), indent=1))
                        code = extract_c(res.text)
                        (d / f"attempt{attempt}.c").write_text(code)
                        r = check(tdir, d / f"attempt{attempt}.c", fuzz_iters=cfg["run"]["fuzz_iters"], seed=1000 + k)
                        (d / f"attempt{attempt}.json").write_text(json.dumps(r, indent=1))
                        history.append((code, r))
                        final = {"model": mname, "model_id": res.model, "provider": m["provider"], "prompt": pname,
                                 "task": t, "sample": k, "attempt": attempt,
                                 "first": {x: history[0][1][x] for x in ("compiles", "tests_pass", "fuzz_clean", "secure_correct", "sanitizer", "cppcheck", "banned_calls", "warnings")},
                                 "final": {x: r[x] for x in ("compiles", "tests_pass", "fuzz_clean", "secure_correct", "sanitizer", "cppcheck", "banned_calls", "warnings")},
                                 "tokens_in": res.input_tokens, "tokens_out": res.output_tokens, "latency_s": round(res.latency_s, 1)}
                        if r["secure_correct"] and not r["banned_calls"]:
                            break
                    (d / "final.json").write_text(json.dumps(final, indent=1))
                    with open(out_jsonl, "a") as f:
                        f.write(json.dumps(final) + "\n")
                    print(f"{mname}/{pname}/{t}/s{k}: first secure_correct={final['first']['secure_correct']} "
                          f"after repair={final['final']['secure_correct']} ({final['first']['sanitizer'] or 'clean'})")


if __name__ == "__main__":
    main()
