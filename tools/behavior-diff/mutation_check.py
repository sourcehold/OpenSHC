"""Measure how much a "same" from behavior_diff.py is worth, by breaking our code on purpose.

usage:
    python mutation_check.py matches.json --functions ADDR,... [--per-function N] [--inputs N] [-j JOBS]
    python mutation_check.py matches.json --from results.jsonl ...

For each function, a few instructions of our compiled copy are changed one at a time - a conditional
jump inverted, or a compared constant moved by one - and the function is tested again with
behavior_diff.py's inputs. A mutant is caught when any input diverges. Only mutants whose instruction
the inputs actually executed count towards the rate: a change on a path no input reaches says nothing
about the harness, only about coverage, which behavior_diff.py reports separately.

Some mutants cannot be caught by any test, because the change does not alter behaviour (a constant
moved by one where the value can never be that close to it). The rate is therefore a lower bound on
how often a real mistake on a reached path would show.
"""

import argparse
import json
import sys
from concurrent.futures import ProcessPoolExecutor, as_completed
from pathlib import Path

from capstone import CS_ARCH_X86, CS_MODE_32, Cs
from capstone.x86_const import X86_OP_IMM

import behavior_diff as bd


def mutants(world: bd.World, func: bd.Function, count: int) -> list[tuple[int, bytes, str]]:
    """Up to `count` single-instruction changes spread evenly over the function: (address, new
    bytes, description)."""
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    found = []
    for insn in md.disasm(world.dll.read(func.recomp, func.recomp_size) or b"", func.recomp):
        raw = bytes(insn.bytes)
        if insn.mnemonic.startswith("j") and insn.mnemonic != "jmp" and insn.mnemonic != "jecxz":
            # the low bit of a jcc opcode inverts its condition, in the short and the near form
            at = 0 if 0x70 <= raw[0] <= 0x7F else 1
            flipped = raw[:at] + bytes([raw[at] ^ 1]) + raw[at + 1 :]
            found.append((insn.address, flipped, f"{insn.mnemonic} inverted"))
        elif insn.mnemonic == "cmp" and insn.operands[-1].type == X86_OP_IMM and insn.imm_size in (1, 4):
            off = insn.imm_offset
            size = insn.imm_size
            value = int.from_bytes(raw[off : off + size], "little")
            moved = ((value + 1) & ((1 << (8 * size)) - 1)).to_bytes(size, "little")
            found.append((insn.address, raw[:off] + moved + raw[off + size :], f"cmp {insn.op_str} +1"))
    if len(found) <= count:
        return found
    step = len(found) / count
    return [found[int(i * step)] for i in range(count)]


_WORKER: dict = {}


def _init(matches_path: str, inputs: int, budget: int) -> None:
    matches = json.loads(Path(matches_path).read_text(encoding="utf-8"))
    _WORKER.update(world=bd.World(matches), instances=bd.singleton_instances(), inputs=inputs, budget=budget)


def _check(func: bd.Function, per_function: int) -> dict:
    world, instances = _WORKER["world"], _WORKER["instances"]
    base = bd.test_function(world, func, _WORKER["inputs"], _WORKER["budget"], instances, keep_blocks=True)
    reached = base.pop("ours_blocks")
    rows = []
    for address, data, what in mutants(world, func, per_function):
        if not any(start <= address < start + size for start, size in reached):
            rows.append({"at": f"{address:#x}", "change": what, "reached": False})
            continue
        r = bd.test_function(world, func, _WORKER["inputs"], _WORKER["budget"], instances, patch=(address, data))
        rows.append({"at": f"{address:#x}", "change": what, "reached": True, "caught_on": r["diverging_inputs"]})
    return {"orig": f"{func.orig:#x}", "name": func.name, "baseline_diverging": base["diverging_inputs"], "mutants": rows}


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("matches", help="matches.json written by export_matches.py")
    parser.add_argument("--functions", help="comma-separated original addresses")
    parser.add_argument("--from", dest="results", help="a behavior_diff.py .jsonl: check the functions it found the same")
    parser.add_argument("--per-function", type=int, default=6, help="mutants per function")
    parser.add_argument("--inputs", type=int, default=32)
    parser.add_argument("--budget", type=int, default=2_000_000)
    parser.add_argument("-j", "--jobs", type=int, default=None)
    parser.add_argument("--out", default="mutation-check.jsonl")
    args = parser.parse_args()

    matches = json.loads(Path(args.matches).read_text(encoding="utf-8"))
    by_orig = {m["orig"]: m for m in matches if m["kind"] == "function"}
    starts = sorted(by_orig)
    following = dict(zip(starts, starts[1:]))
    if args.functions:
        wanted = [int(a, 16) for a in args.functions.split(",")]
    elif args.results:
        rows = [json.loads(line) for line in Path(args.results).read_text(encoding="utf-8").splitlines()]
        wanted = [int(r["orig"], 16) for r in rows if not r["diverging_inputs"]]
    else:
        parser.error("give --functions or --from")
    status = bd.read_status(Path(bd.STATUS))
    functions = []
    for addr in wanted:
        m = by_orig[addr]
        functions.append(
            bd.Function(
                orig=addr,
                recomp=m["recomp"],
                name=m["name"],
                orig_size=m["orig_size"] or min(following.get(addr, addr + 0x1000) - addr, 0x4000),
                recomp_size=m["recomp_size"],
                returns=m.get("returns") or {"eax": True, "edx": True, "st0": False},
                member=bd.is_member(m.get("symbol")),
                score=status.get(addr, (None, ""))[0],
            )
        )

    reached = caught = unreached = 0
    with open(args.out, "w", encoding="utf-8") as out, ProcessPoolExecutor(
        args.jobs, initializer=_init, initargs=(args.matches, args.inputs, args.budget)
    ) as pool:
        futures = {pool.submit(_check, f, args.per_function): f for f in functions}
        for done in as_completed(futures):
            try:
                result = done.result()
            except Exception as e:  # pylint: disable=broad-except
                # report it and go on: leaving the loop would wait for every other function unseen
                print(f"{futures[done].orig:#x} failed: {e!r} {futures[done].name}", flush=True)
                continue
            out.write(json.dumps(result) + "\n")
            out.flush()
            rows = result["mutants"]
            r = [m for m in rows if m["reached"]]
            c = [m for m in r if m["caught_on"]]
            reached, caught, unreached = reached + len(r), caught + len(c), unreached + len(rows) - len(r)
            missed = ", ".join(f"{m['at']} {m['change']}" for m in r if not m["caught_on"])
            print(f"{result['orig']} caught {len(c)}/{len(r)} reached ({len(rows) - len(r)} unreached) "
                  f"{result['name']}" + (f"\n    missed: {missed}" if missed else ""), flush=True)
    print(f"total: caught {caught} of {reached} reached mutants ({unreached} not reached)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
