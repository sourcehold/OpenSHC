"""Play matches in an exe built with -DOPENSHC_BENCHMARK=ON, time them, and compare builds in speed and in result.

  benchmark.py run EXE OUT [--runs N] [--suite NAME] [--sample] [--game DIR]
  benchmark.py report OUT                 times of one build
  benchmark.py compare OUT_A OUT_B        times next to each other, and whether the game states and pictures are equal
  benchmark.py profile OUT [--phase tick|map|zoomed-out|interface|show|other] [--match N] [--callers NAME | --addresses NAME]

The matches repeat exactly: the random seed and the clock are fixed and every player is an AI. So tick 5000 does the same
work in every run, and the fastest of N runs per tick is its cost without most of the disturbance by other programs.

`run` writes one folder per run to OUT. The states are hashed every INTERVAL ticks (src/OpenSHC/Benchmark/Benchmark.hpp
says what is hashed). --sample also records where the time goes; it slows the game a little, so do not compare those times.
"""

import argparse
import bisect
import collections
import json
import os
import re
import struct
import subprocess
import sys
import time
from pathlib import Path

import numpy

INTERVAL = 200
# ticks, players, soldiers per player for a battle, its tick, seconds in the real main loop, map, INTERVAL if another;
# frames are drawn every ten intervals
SUITES = {
    "quick": [(6000, 8, 0, 0, 0, "Close Encounters")],
    "standard": [
        (40000, 8, 0, 0, 0, "Close Encounters"),
        (40000, 8, 0, 0, 0, "Craggy Cliffs"),
        (40000, 8, 0, 0, 0, "Crete Peninsula"),
        (12000, 8, 120, 6000, 0, "Close Encounters"),
        (12000, 8, 120, 6000, 0, "Craggy Cliffs"),
    ],
    "draw": [(12000, 8, 120, 6000, 0, "Close Encounters", 20)],
    # one real main loop per start of the game, as the game ends with it
    "live": [(20000, 8, 0, 0, 30, "Close Encounters")],
    "live-battle": [(6500, 8, 120, 6000, 30, "Close Encounters")],
}
PHASES = ["none", "tick", "map", "interface", "show", "other", "zoomed-out"]


def frequency(folder):
    return int(re.search(r"frequency (\d+)", (folder / "log.txt").read_text()).group(1))


def run(args):
    exe = Path(args.exe).resolve()
    game = Path(args.game).resolve()
    for index in range(args.runs):
        out = Path(args.out).resolve() / ("run%d" % index)
        out.mkdir(parents=True, exist_ok=True)
        for old in out.iterdir():
            old.unlink()
        matches = SUITES[args.suite]
        (out / "info.json").write_text(json.dumps({"exe": str(exe), "suite": args.suite, "sample": args.sample}))
        env = dict(os.environ, OPENSHC_BENCHMARK=str(out), __COMPAT_LAYER="HighDpiAware")
        # every match gets a fresh start of the game, so nothing is left over from the one before
        for number, m in reversed(list(enumerate(matches))):
            interval = m[6] if len(m) > 6 else INTERVAL
            (out / "list.txt").write_text(
                "%d %d %d %d %d %d %d %s" % (m[0], m[1], m[2], m[3], interval, m[4], args.sample, m[5]))
            start = time.time()
            code = subprocess.call([str(exe)], cwd=game, env=env)
            text = (out / "log.txt").read_text() if (out / "log.txt").exists() else ""
            if "done" not in text:
                sys.exit("the game ended with code %#x before the end:\n%s" % (code & 0xFFFFFFFF, text))
            print("run %d, %s: %.0f s, %s" % (index, name_of(m), time.time() - start, " / ".join(text.splitlines()[1:-1])))
            if number != 0:
                for path in list(out.glob("0.*")):
                    path.replace(out / (str(number) + path.name[1:]))


def runs_of(out):
    return sorted(p for p in Path(out).iterdir() if p.name.startswith("run") and (p / "log.txt").exists())


def ticks_of(out, match):
    """Milliseconds per tick, the fastest run of each."""
    rows = [numpy.fromfile(r / ("%d.ticks.bin" % match), dtype="<u4") * 1000.0 / frequency(r) for r in runs_of(out)]
    return numpy.min(rows, axis=0)


def frames_of(out, match):
    """{(tick, view): (map ms, interface ms)}, the fastest of all repeats, and the hashes in order."""
    times, hashes = {}, []
    for number, folder in enumerate(runs_of(out)):
        per_ms = frequency(folder) / 1000.0
        for line in (folder / ("%d.frames.txt" % match)).read_text().splitlines():
            f = line.split()
            key = int(f[0]), int(f[1])
            new = int(f[3]) / per_ms, int(f[4]) / per_ms
            old = times.get(key, (1e9, 1e9))
            times[key] = min(old[0], new[0]), min(old[1], new[1])
            if number == 0:
                hashes.append((f[0], f[1], f[2], f[5:]))
    return times, hashes


def matches_of(out):
    return SUITES[json.loads((runs_of(out)[0] / "info.json").read_text())["suite"]]


def tick_numbers(ticks):
    slowest = numpy.sort(ticks)[-max(1, len(ticks) // 100):]
    return [ticks.mean(), numpy.percentile(ticks, 50), slowest.mean(), ticks.max(), (ticks > 10).sum(), (ticks > 25).sum()]


NAMES = ["average", "median", "slowest 1%", "worst", "over 10 ms", "over 25 ms"]


def name_of(match):
    return match[5] + (", battle" if match[2] else "")


def report(args):
    for i, match in enumerate(matches_of(args.out)):
        print(name_of(match))
        for n, value in zip(NAMES, tick_numbers(ticks_of(args.out, i))):
            print("  tick %-12s %9.3f" % (n, value))
        times, _ = frames_of(args.out, i)
        for view in sorted({k[1] for k in times}):
            values = numpy.array([v for k, v in times.items() if k[1] == view])
            print("  frame view %d: map %6.2f ms (worst %6.2f), overlays and minimap %5.2f ms"
                  % (view, values[:, 0].mean(), values[:, 0].max(), values[:, 1].mean()))
    for folder in runs_of(args.out):
        if (folder / "99.live.bin").exists():
            live(folder)


def live(folder):
    rows = numpy.fromfile(folder / "99.live.bin", dtype="<u4").reshape(-1, 7)
    ms = rows[:, 1:6] * 1000.0 / frequency(folder)
    total = ms.sum(axis=1)
    print("%s: %d rounds of the main loop in %.1f s, %.1f per second; %d ticks"
          % (folder.name, len(rows), total.sum() / 1000, len(rows) * 1000 / total.sum(), rows[-1, 6] - rows[0, 6]))
    for n, column in zip(PHASES[1:], ms.T):
        print("  %-10s average %6.2f ms, slowest 1%% from %6.2f ms, %5.1f%% of the time"
              % (n, column.mean(), numpy.percentile(column, 99), 100 * column.sum() / total.sum()))
    print("  round      average %6.2f ms, slowest 1%% from %6.2f ms, worst %6.2f ms"
          % (total.mean(), numpy.percentile(total, 99), total.max()))


def compare(args):
    equal = True
    parts = "units buildings entities landscape groups map game ai castles walls troops random".split()
    for i, match in enumerate(matches_of(args.a)):
        print(name_of(match))
        a, b = ticks_of(args.a, i), ticks_of(args.b, i)
        for n, x, y in zip(NAMES, tick_numbers(a), tick_numbers(b)):
            print("  tick %-12s %9.3f -> %9.3f  %+6.1f%%" % (n, x, y, 100 * (y / x - 1) if x else 0))
        (ta, ha), (tb, hb) = frames_of(args.a, i), frames_of(args.b, i)
        for zoom, label in ((0, "normal"), (1, "zoomed out")):
            keys = [k for k in ta if (k[1] in (1, 3, 5, 6)) == bool(zoom)]
            for column, what in ((0, "map"), (1, "overlays")):
                x = numpy.mean([ta[k][column] for k in keys])
                y = numpy.mean([tb[k][column] for k in keys])
                print("  %-8s %-10s %7.3f -> %9.3f  %+6.1f%%" % (what, label, x, y, 100 * (y / x - 1)))
        texts = [(runs_of(o)[0] / ("%d.state.txt" % i)).read_text().splitlines() for o in (args.a, args.b)]
        bad = {}
        for x, y in zip(*texts):
            for part, u, v in zip(parts, x.split()[1:], y.split()[1:]):
                if u != v:
                    bad.setdefault(part, x.split()[0])
        print("  game state: %s in %d checkpoints" % (
            "DIFFERENT from " + ", ".join("%s at tick %s" % p for p in bad.items()) if bad else "equal", len(texts[0])))
        wrong = [x[:3] for x, y in zip(ha, hb) if x != y]
        print("  pictures: %s" % ("%d of %d DIFFERENT, first tick/view/repeat %s" % (len(wrong), len(ha), "/".join(wrong[0]))
                                  if wrong else "all %d equal" % len(ha)))
        equal = equal and not bad and not wrong and len(texts[0]) == len(texts[1])
    sys.exit(0 if equal else 1)


class Program:
    """Functions of the exe by address, from the linker's map file, and its code bytes."""

    def __init__(self, exe):
        exe = Path(exe)
        data = exe.read_bytes()
        pe = struct.unpack_from("<I", data, 0x3C)[0]
        count, optional = struct.unpack_from("<H", data, pe + 6)[0], struct.unpack_from("<H", data, pe + 20)[0]
        self.base = struct.unpack_from("<I", data, pe + 52)[0]
        first = pe + 24 + optional
        name, size, rva, raw_size, raw = struct.unpack_from("<8sIIII", data, first)
        self.start, self.code = self.base + rva, data[raw:raw + raw_size]
        found = {}
        for line in exe.with_suffix(".map").read_text(errors="replace").splitlines():
            m = re.match(r" 0001:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8}) f", line)
            if m:
                found.setdefault(int(m.group(2), 16), self.plain(m.group(1)))
        self.addresses = sorted(found)
        self.names = [found[a] for a in self.addresses]

    @staticmethod
    def plain(symbol):
        m = re.match(r"\?\??([^@]+(?:@[^@]+)?)@", symbol)
        return "::".join(reversed(m.group(1).split("@"))) if m else symbol

    def function(self, address):
        i = bisect.bisect_right(self.addresses, address) - 1
        if i < 0 or not self.start <= address < self.start + len(self.code):
            return None
        return i

    def call_target(self, address):
        """The function that the call before a return address goes to: an index, -1 if unknown, None if it is no call."""
        at = address - self.start
        if at < 7 or at > len(self.code):
            return None
        if self.code[at - 5] == 0xE8:
            target = (address + struct.unpack_from("<i", self.code, at - 4)[0]) & 0xFFFFFFFF
            i = self.function(target)
            if i is not None and self.addresses[i] == target:
                return i
        for length in (2, 3, 4, 6, 7):
            if self.code[at - length] == 0xFF and self.code[at - length + 1] >> 3 & 7 == 2:
                return -1
        return None

    def callers(self, address, stack):
        """The function an address is in and its callers, outwards."""
        current = self.function(address)
        chain = [current] if current is not None else []
        for word in stack:
            if word == 0:
                break
            target = self.call_target(int(word))
            if target is None or (current is not None and target not in (-1, current)):
                continue
            current = self.function(int(word))
            chain.append(current)
        return chain


def profile(args):
    folder = runs_of(args.out)[0]
    program = Program(json.loads((folder / "info.json").read_text())["exe"])
    own, inside, calls, total = collections.Counter(), collections.Counter(), collections.Counter(), 0
    addresses = collections.Counter()
    for path in sorted(folder.glob("*.samples.bin")):
        if args.match is not None and path.name != "%d.samples.bin" % args.match:
            continue
        for row in numpy.fromfile(path, dtype="<u4").reshape(-1, 50):
            if args.phase and PHASES[row[0]] != args.phase:
                continue
            total += 1
            chain = program.callers(int(row[1]), row[2:])
            names = [program.names[i] for i in chain]
            top = names[0] if program.function(int(row[1])) is not None else "(Windows or a library)"
            own[top] += 1
            if args.addresses and args.addresses in top:
                addresses[int(row[1])] += 1
            for n in set(names):
                inside[n] += 1
            if args.callers:
                for inner, outer in zip(names, names[1:]):
                    if args.callers in inner:
                        calls[outer] += 1
                        break
    print("%d samples" % total)
    if args.addresses:
        for a, c in sorted(addresses.most_common(args.top)):
            i = program.function(a)
            print("%6.1f%%  %08x  %s + %#x" % (100.0 * c / total, a, program.names[i], a - program.addresses[i]))
        return
    if args.callers:
        for n, c in calls.most_common(args.top):
            print("%6.1f%%  called from %s" % (100.0 * c / total, n))
        return
    print("  own   with callees")
    for n, c in own.most_common(args.top):
        print("%5.1f%%  %5.1f%%  %s" % (100.0 * c / total, 100.0 * inside[n] / total, n))
    print("most time with callees:")
    for n, c in inside.most_common(args.top):
        print("%5.1f%%  %5.1f%%  %s" % (100.0 * own[n] / total, 100.0 * c / total, n))


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    commands = parser.add_subparsers(dest="command", required=True)
    p = commands.add_parser("run")
    p.add_argument("exe")
    p.add_argument("out")
    p.add_argument("--runs", type=int, default=3)
    p.add_argument("--suite", choices=SUITES, default="standard")
    p.add_argument("--sample", action="store_true")
    p.add_argument("--game", default="_original/original", help="the game's folder")
    p.set_defaults(call=run)
    p = commands.add_parser("report")
    p.add_argument("out")
    p.set_defaults(call=report)
    p = commands.add_parser("compare")
    p.add_argument("a")
    p.add_argument("b")
    p.set_defaults(call=compare)
    p = commands.add_parser("profile")
    p.add_argument("out")
    p.add_argument("--phase", choices=PHASES[1:])
    p.add_argument("--match", type=int)
    p.add_argument("--callers", help="show who calls this function")
    p.add_argument("--addresses", help="show the hottest instructions of this function")
    p.add_argument("--top", type=int, default=35)
    p.set_defaults(call=profile)
    args = parser.parse_args()
    args.call(args)


if __name__ == "__main__":
    main()
