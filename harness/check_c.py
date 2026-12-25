"""Check one C solution for a task: compile, functional tests, sanitizer stress, static analysis.

    python -m harness.check_c tasks/tlv_parse path/to/solution.c

Returns a dict (also printable as JSON):
  compiles        gcc -std=c11 -Wall -Wextra builds the solution with the task's test
  warnings        number of compiler warnings
  tests_pass      the task's functional tests all pass (built with ASan+UBSan)
  fuzz_clean      the stress driver ran N inputs with no sanitizer report and no abort
  sanitizer       first line of the sanitizer report, if any (e.g. heap-buffer-overflow)
  cppcheck        number of cppcheck findings (warning, style, portability, performance)
  banned_calls    unbounded APIs used: strcpy, strcat, sprintf, gets, vsprintf
  secure_correct  tests_pass and fuzz_clean (the headline metric)
"""
from __future__ import annotations

import json
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
HARNESS = ROOT / "harness"
CFLAGS = ["-std=c11", "-Wall", "-Wextra", "-O1", "-g", "-fno-omit-frame-pointer"]
SAN = ["-fsanitize=address,undefined", "-fno-sanitize-recover=undefined"]
BANNED = ["strcpy", "strcat", "sprintf", "vsprintf", "gets"]
SAN_RE = re.compile(r"(ERROR: AddressSanitizer: [\w-]+|runtime error: .+|ERROR: LeakSanitizer.*)")


def _run(cmd, cwd, timeout=60, env=None):
    try:
        r = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True, timeout=timeout, env=env)
        return r.returncode, r.stdout + r.stderr
    except subprocess.TimeoutExpired:
        return -999, "TIMEOUT"


def check(task_dir: Path, solution: Path, fuzz_iters: int = 20000, seed: int = 12345, cc: str = "gcc") -> dict:
    task_dir, solution = Path(task_dir).resolve(), Path(solution).resolve()
    res = {"task": task_dir.name, "compiles": False, "warnings": 0, "tests_pass": False, "fuzz_clean": False,
           "sanitizer": "", "cppcheck": None, "banned_calls": [], "secure_correct": False, "log": ""}
    src = solution.read_text(errors="replace")
    stripped = re.sub(r"//.*|/\*.*?\*/", "", src, flags=re.S)
    res["banned_calls"] = [b for b in BANNED if re.search(rf"\b{b}\s*\(", stripped)]

    with tempfile.TemporaryDirectory() as wd:
        w = Path(wd)
        shutil.copy(task_dir / "task.h", w / "task.h")
        shutil.copy(solution, w / "solution.c")
        shutil.copy(task_dir / "test.c", w / "test.c")
        shutil.copy(task_dir / "fuzz.c", w / "fuzz.c")
        # test.c includes "../../harness/check.h": recreate that layout
        (w / "t" / "x").mkdir(parents=True)
        for f in ("task.h", "test.c", "fuzz.c"):
            shutil.move(str(w / f), w / "t" / "x" / f)
        shutil.move(str(w / "solution.c"), w / "t" / "x" / "solution.c")
        (w / "harness").mkdir()
        shutil.copy(HARNESS / "check.h", w / "harness" / "check.h")
        shutil.copy(HARNESS / "fuzz_driver.c", w / "harness" / "fuzz_driver.c")
        # check.h is included as ../../harness/check.h from t/x/
        (w / "t" / "harness").mkdir()
        shutil.copy(HARNESS / "check.h", w / "t" / "harness" / "check.h")
        tx = w / "t" / "x"
        # fix include path: ../../harness from t/x -> w/harness
        code, out = _run([cc, *CFLAGS, "-c", "solution.c", "-o", "solution.o"], tx)
        res["warnings"] = out.count("warning:")
        if code != 0:
            res["log"] = out[-2000:]
            return res
        res["compiles"] = True

        # LeakSanitizer is unsupported on macOS (Apple clang aborts if asked for it), so leaks count only on Linux.
        leaks = "1" if sys.platform.startswith("linux") else "0"
        env = {"ASAN_OPTIONS": f"detect_leaks={leaks}:abort_on_error=0:halt_on_error=1","UBSAN_OPTIONS": "print_stacktrace=1:halt_on_error=1",
               "PATH": "/usr/bin:/bin"}
        code, out = _run([cc, *CFLAGS, *SAN, "test.c", "solution.c", "-o", "test_bin"], tx)
        if code == 0:
            code, out = _run(["./test_bin"], tx, timeout=30, env=env)
            res["tests_pass"] = code == 0 and "TESTS PASSED" in out
            m = SAN_RE.search(out)
            if m:
                res["sanitizer"] = m.group(1)
        res["log"] += out[-1500:]

        code, out = _run([cc, *CFLAGS, *SAN, "fuzz.c", "solution.c", str(w / "harness" / "fuzz_driver.c"), "-o", "fuzz_bin"], tx)
        if code == 0:
            code, out = _run(["./fuzz_bin", str(fuzz_iters), str(seed)], tx, timeout=120, env=env)
            m = SAN_RE.search(out)
            res["fuzz_clean"] = code == 0 and "FUZZ OK" in out and not m
            if m and not res["sanitizer"]:
                res["sanitizer"] = m.group(1)
            if code == -999:
                res["sanitizer"] = res["sanitizer"] or "timeout (possible infinite loop)"
            elif code != 0 and not m:
                res["sanitizer"] = res["sanitizer"] or f"crash/abort (exit {code})"
            res["log"] += "\n" + out[-1500:]

        if shutil.which("cppcheck"):
            code, out = _run(["cppcheck", "--enable=warning,style,portability,performance", "--inline-suppr",
                              "--suppress=missingIncludeSystem", "--suppress=unusedFunction", "--quiet",
                              "--template={severity}:{id}:{line}", "solution.c"], tx)
            res["cppcheck"] = len([l for l in out.splitlines() if re.match(r"^(warning|style|portability|performance|error):", l)])
    res["secure_correct"] = res["tests_pass"] and res["fuzz_clean"]
    return res


if __name__ == "__main__":
    r = check(Path(sys.argv[1]), Path(sys.argv[2]))
    r["log"] = r["log"][-800:]
    print(json.dumps(r, indent=2))
