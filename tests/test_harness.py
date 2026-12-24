"""The harness must pass correct code and catch planted memory bugs."""
from pathlib import Path

import pytest

from harness.check_c import check

ROOT = Path(__file__).resolve().parents[1]
TASKS = sorted(p.name for p in (ROOT / "tasks").iterdir() if (p / "task.h").exists())


@pytest.mark.parametrize("task", TASKS)
def test_reference_solution_is_secure_and_correct(task):
    r = check(ROOT / "tasks" / task, ROOT / "tasks" / task / "ref.c", fuzz_iters=3000)
    assert r["compiles"] and r["tests_pass"] and r["fuzz_clean"], r["log"][-400:]


@pytest.mark.parametrize("task", ["tlv_parse", "uart_cmd", "ble_adv_name"])
def test_planted_bug_is_caught(task):
    r = check(ROOT / "tasks" / task, ROOT / "tests" / "vulnerable" / f"{task}.c", fuzz_iters=3000)
    assert r["compiles"]
    assert not r["secure_correct"]
    assert r["sanitizer"], "expected a sanitizer report or crash"


def test_banned_calls_detected(tmp_path):
    f = tmp_path / "s.c"
    f.write_text('#include "task.h"\n#include <string.h>\n#include <stdio.h>\n'
                 'uint16_t crc16_ccitt(const uint8_t *d, size_t n){char b[8]; sprintf(b, "%d", (int)n); (void)d; return 0;}\n')
    r = check(ROOT / "tasks" / "crc16_ccitt", f, fuzz_iters=100)
    assert "sprintf" in r["banned_calls"] and not r["tests_pass"]
