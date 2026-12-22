#!/usr/bin/env python3
"""Black-box regression checks for push_swap and its bonus checker."""

from itertools import permutations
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
        timeout=10,
    )


def replay(values, moves):
    """Independent model: index zero is the top of each stack."""
    a = [int(n) for arg in values for n in str(arg).split()]
    b = []
    expected = sorted(a)
    for op in moves.splitlines():
        if op in ("pa", "pb"):
            src, dst = (b, a) if op == "pa" else (a, b)
            if src:
                dst.insert(0, src.pop(0))
            continue
        if op not in "sa sb ss ra rb rr rra rrb rrr".split():
            raise AssertionError(f"unknown instruction {op!r}")
        for stack, name in ((a, "a"), (b, "b")):
            if len(stack) < 2 or op[-1] not in (name, "s", "r"):
                continue
            if op.startswith("s"):
                stack[0], stack[1] = stack[1], stack[0]
            elif len(op) == 3:
                stack.insert(0, stack.pop())
            else:
                stack.append(stack.pop(0))
    return "OK" if a == expected and not b else "KO"


def check_stream(values, moves):
    result = run(CHECKER, values, moves)
    expected = replay(values, moves) + "\n"
    if result.returncode or result.stderr or result.stdout != expected:
        raise AssertionError((values, moves[:50], expected, result))


def check_sorted(values):
    result = run(PUSH_SWAP, values)
    if result.returncode != 0:
        raise AssertionError(f"push_swap failed for {values}: {result.stderr}")
    if result.stderr or replay(values, result.stdout) != "OK":
        raise AssertionError(f"independent replay failed for {values}")
    checked = run(CHECKER, values, result.stdout)
    if checked.returncode != 0 or checked.stdout != "OK\n":
        raise AssertionError(
            f"checker rejected {values}: {checked.stdout!r} {checked.stderr!r}"
        )
    return len(result.stdout.splitlines())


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
    for size in range(1, 6):
        cases.extend(permutations(range(size)))
    rng = random.Random(42)
    for size in (100, 500):
        cases.extend(rng.sample(range(size), size) for _ in range(8))
    for size in (2, 3, 5, 10, 50, 100):
        for _ in range(8):
            values = list(range(-(size // 2), size - size // 2))
            rng.shuffle(values)
            cases.append(values)
    move_count = 0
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
        ["1", ""],
        ["   ", "2"],
        ["+0", "-0"],
        ["18446744073709551616"],
        ["-18446744073709551616"],
        ["9" * 4096],
        ["1 2 3", "+2"],
        ["-+1"],
        ["1 2-3"],
    ]
    for program in (PUSH_SWAP, CHECKER):
        empty = run(program)
        if empty.returncode or empty.stdout or empty.stderr:
            raise AssertionError(empty)
        for values in invalid_cases:
            result = run(program, values)
            if result.returncode != 1 or result.stderr != "Error\n" or result.stdout:
                raise AssertionError(result)
    bad = ["sa", "sa\x00x\n", "\n", "sa \n", "sa\r\n", "bad\n",
           "sa\nra", "r" * 4096 + "\n"]
    for moves in bad:
        result = run(CHECKER, [1, 2], moves)
        if result.returncode != 1 or result.stderr != "Error\n" or result.stdout:
            raise AssertionError(result)
    ops = "sa sb ss ra rb rr rra rrb rrr pa pb".split()
    streams = [([1], prefix + op + "\n") for op in ops for prefix in ("", "pb\n")]
    streams += [([2, 1], "sa\n" * 1025), ([2, 1], "rr\n"), ([2, 1], "ss\n"),
                ([1, 2], "pb\npb\nrrr\npa\npa\n")]
    for op in ops:
        for _ in range(20):
            moves = [op] + rng.choices(ops, k=15)
            streams.append(([2, 1, 3], "\n".join(moves) + "\n"))
    for values, moves in streams:
        check_stream(values, moves)
    print(f"{len(cases)} sorts, {len(streams)} streams, "
          f"{2 * len(invalid_cases) + len(bad)} invalid inputs, {move_count} moves")
    return 0


if __name__ == "__main__":
    sys.exit(main())
