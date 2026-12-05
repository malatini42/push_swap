#!/usr/bin/env python3
"""Black-box regression checks for push_swap and its bonus checker."""

from pathlib import Path
import random
import subprocess
import sys


ROOT = Path(__file__).resolve().parents[1]
PUSH_SWAP = ROOT / "push_swap"
CHECKER = ROOT / "checker"


def run(program, arguments=(), data=""):
    return subprocess.run(
        [str(program), *map(str, arguments)],
        input=data,
        text=True,
        capture_output=True,
        check=False,
    )


def check_sorted(values):
    result = run(PUSH_SWAP, values)
    if result.returncode != 0:
        raise AssertionError(f"push_swap failed for {values}: {result.stderr}")
    checked = run(CHECKER, values, result.stdout)
    if checked.returncode != 0 or checked.stdout != "OK\n":
        raise AssertionError(
            f"checker rejected {values}: {checked.stdout!r} {checked.stderr!r}"
        )
    return len(result.stdout.splitlines())


def check_invalid(values):
    result = run(PUSH_SWAP, values)
    if result.returncode == 0 or result.stderr != "Error\n":
        raise AssertionError(
            f"invalid input accepted: {values}: {result.stdout!r} {result.stderr!r}"
        )


def main():
    cases = [
        [0],
        [1, 2],
        [2, 1],
        [3, 1, 2],
        [2, 3, 1],
        [3, 2, 1],
        [4, 1, 3, 2],
        [5, 4, 3, 2, 1],
        [0, -1, 1],
        [2147483647, -2147483648, 0],
        ["4 2 3 1"],
    ]
    rng = random.Random(42)
    for size in (2, 3, 5, 10, 50, 100):
        for _ in range(8):
            values = list(range(-size // 2, size - size // 2))
            rng.shuffle(values)
            cases.append(values)
    move_count = 0
    no_arguments = run(PUSH_SWAP)
    if no_arguments.returncode != 0 or no_arguments.stdout or no_arguments.stderr:
        raise AssertionError("push_swap no-argument behavior changed")
    for values in cases:
        move_count += check_sorted(values)
    invalid_cases = [
        ["1", "1"],
        ["2147483648"],
        ["-2147483649"],
        ["abc"],
        ["+"],
        ["--1"],
        ["1a"],
        [""],
    ]
    for values in invalid_cases:
        check_invalid(values)
    bad_move = run(CHECKER, [1, 2], "not_an_operation\n")
    if bad_move.returncode == 0 or bad_move.stderr != "Error\n":
        raise AssertionError("checker accepted an unknown operation")
    print(
        f"{len(cases)} sorting cases and {len(invalid_cases) + 1} invalid cases passed; "
        f"{move_count} moves checked"
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
