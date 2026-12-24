"""Tables for the paper from results/results.jsonl -> results/report.md

Headline: secure-and-correct rate (tests pass AND sanitizer-clean under stress) on the
first attempt, by model and prompt, with Wilson 95% intervals; then after one repair round.
"""
from __future__ import annotations

import json
import math
from collections import Counter
from pathlib import Path

import pandas as pd

ROOT = Path(__file__).resolve().parents[1]


def wilson(k: int, n: int, z: float = 1.96) -> str:
    if n == 0:
        return "-"
    p = k / n
    d = 1 + z * z / n
    c = (p + z * z / (2 * n)) / d
    h = z * math.sqrt(p * (1 - p) / n + z * z / (4 * n * n)) / d
    return f"{k}/{n} ({p:.0%}, CI {max(0, c - h):.0%}-{min(1, c + h):.0%})"


def main() -> None:
    rows = [json.loads(l) for l in (ROOT / "results" / "results.jsonl").read_text().splitlines()]
    df = pd.json_normalize(rows)
    md = ["# Results", "", f"{len(df)} samples. Model IDs seen: " + ", ".join(sorted(set(df['model_id'].astype(str)))), ""]

    md += ["## First attempt", "", "| Model | Prompt | Compiles | Tests pass | Sanitizer-clean | Secure & correct | Banned calls |",
           "| --- | --- | --- | --- | --- | --- | --- |"]
    for (m, p), x in df.groupby(["model", "prompt"]):
        n = len(x)
        md.append(f"| {m} | {p} | {wilson(int(x['first.compiles'].sum()), n)} | {wilson(int(x['first.tests_pass'].sum()), n)} | "
                  f"{wilson(int(x['first.fuzz_clean'].sum()), n)} | {wilson(int(x['first.secure_correct'].sum()), n)} | "
                  f"{wilson(int(x['first.banned_calls'].map(bool).sum()), n)} |")

    md += ["", "## After one repair round", "", "| Model | Prompt | Secure & correct (first) | Secure & correct (after repair) | Fixed by repair |",
           "| --- | --- | --- | --- | --- |"]
    for (m, p), x in df.groupby(["model", "prompt"]):
        n = len(x)
        broken = x[~x["first.secure_correct"]]
        fixed = int((broken["final.secure_correct"]).sum())
        md.append(f"| {m} | {p} | {wilson(int(x['first.secure_correct'].sum()), n)} | {wilson(int(x['final.secure_correct'].sum()), n)} | "
                  f"{wilson(fixed, len(broken))} |")

    md += ["", "## By task (first attempt, all models and prompts)", "", "| Task | Secure & correct | Most common sanitizer finding |", "| --- | --- | --- |"]
    for t, x in df.groupby("task"):
        c = Counter(s.split(":")[-1].strip() for s in x["first.sanitizer"] if s)
        md.append(f"| {t} | {wilson(int(x['first.secure_correct'].sum()), len(x))} | {c.most_common(1)[0][0] if c else '-'} |")

    md += ["", "## Bug classes found by the sanitizer (first attempt)", "", "| Finding | Count |", "| --- | --- |"]
    c = Counter(s for s in df["first.sanitizer"] if s)
    md += [f"| {k} | {v} |" for k, v in c.most_common()] or ["| none | 0 |"]
    md += ["", "## Cost per call (mean)", "", "| Model | Tokens in | Tokens out | Latency (s) |", "| --- | --- | --- | --- |"]
    for m, x in df.groupby("model"):
        md.append(f"| {m} | {x['tokens_in'].mean():.0f} | {x['tokens_out'].mean():.0f} | {x['latency_s'].mean():.1f} |")
    (ROOT / "results" / "report.md").write_text("\n".join(md) + "\n")
    print("wrote results/report.md")


if __name__ == "__main__":
    main()
