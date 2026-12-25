"""Re-check every saved solution on Linux (LeakSanitizer on) with a heavier stress test.

    python -m scripts.recheck [--iters 200000] [--seeds 3]

The model runs may happen on macOS, where LeakSanitizer is unavailable. Generated code is saved
under results/runs/, so this re-runs the checker over it without calling any model again.
Writes results/recheck.jsonl (one line per first and final attempt) and prints a summary.
"""
from __future__ import annotations

import argparse
import json
import sys
from collections import defaultdict
from pathlib import Path

from harness.check_c import check

ROOT = Path(__file__).resolve().parents[1]


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--iters", type=int, default=200000)
    ap.add_argument("--seeds", type=int, default=3)
    a = ap.parse_args()
    if not sys.platform.startswith("linux"):
        print("warning: not on Linux, so leaks are not checked")

    out = ROOT / "results" / "recheck.jsonl"
    rows = []
    for final in sorted((ROOT / "results" / "runs").glob("*/*/*/s*/final.json")):
        d = final.parent
        model, prompt, task, sample = d.parts[-4], d.parts[-3], d.parts[-2], int(d.name[1:])
        attempts = sorted(d.glob("attempt*.c"))
        pairs = [("first", attempts[0])] + ([("final", attempts[-1])] if len(attempts) > 1 else [])
        for label, src in pairs:
            per_seed = [check(ROOT / "tasks" / task, src, fuzz_iters=a.iters, seed=7000 + 97 * s + sample)
                        for s in range(a.seeds)]
            bad = [r for r in per_seed if not r["secure_correct"]]
            r0 = bad[0] if bad else per_seed[0]
            rows.append({"model": model, "prompt": prompt, "task": task, "sample": sample, "which": label,
                         "file": str(src.relative_to(ROOT)), "secure_correct": not bad,
                         "tests_pass": all(r["tests_pass"] for r in per_seed),
                         "fuzz_clean": all(r["fuzz_clean"] for r in per_seed),
                         "sanitizer": r0["sanitizer"], "cppcheck": r0["cppcheck"],
                         "banned_calls": r0["banned_calls"], "warnings": r0["warnings"]})
            print(model, prompt, task, sample, label, "OK" if not bad else f"FAIL {r0['sanitizer'][:60]}", flush=True)
    out.write_text("".join(json.dumps(r) + "\n" for r in rows))

    agg = defaultdict(lambda: [0, 0])
    for r in rows:
        if r["which"] == "first":
            k = (r["model"], r["prompt"])
            agg[k][0] += r["secure_correct"]
            agg[k][1] += 1
    print("\nfirst-attempt secure_correct on Linux re-check:")
    for k, (ok, n) in sorted(agg.items()):
        print(f"  {k[0]:8s} {k[1]:7s} {ok}/{n}")


if __name__ == "__main__":
    main()
