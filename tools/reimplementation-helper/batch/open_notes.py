"""Write one hand-over note per function that is not at 100% yet: status/open/<address>_<name>.md.

usage: open_notes.py [--targets FILE]

Each note has a generated head (score, source file, the status line's note, the kept best-raw source, the
commands to reproduce the diff) and a hand-written part below the `<!-- notes -->` line. Regenerating rewrites the
head and keeps everything below that line, so findings written there are never lost. A note whose function has
reached 100% is deleted. Run from the repository root.

--targets FILE adds the branches that land on another instruction than in the original, from saved output of
`quick_diff.py --targets` runs (blocks headed `== path name`, as written by a loop over the open functions).
"""
import re
import subprocess
import sys
from pathlib import Path

STATUS = Path('status/addresses-SHC-3BB0A8C1.txt')
OUT = Path('status/open')
MARK = '<!-- notes -->'
LINE = re.compile(r'SHC_3BB0A8C1_(0x[0-9A-F]+) \| ([\d.]+)% \| ?(.*)')


def sources(addresses):
    """{address: (path, function name)} for the `// FUNCTION:` markers under src/."""
    found = {}
    r = subprocess.run(['git', 'grep', '-n', '-A1', 'FUNCTION: STRONGHOLDCRUSADER 0x', '--', 'src'],
                       capture_output=True, text=True, encoding='utf-8')
    lines = r.stdout.split('\n')
    for i, l in enumerate(lines):
        m = re.match(r'(.*?):\d+:.*FUNCTION: STRONGHOLDCRUSADER (0x[0-9A-Fa-f]+)', l)
        if not m:
            continue
        address = '0x' + m.group(2)[2:].upper()
        if address not in addresses:
            continue
        nxt = lines[i + 1] if i + 1 < len(lines) else ''
        n = re.search(r'(\w+)\(', nxt.split('-', 2)[-1])
        found[address] = (m.group(1), n.group(1) if n else Path(m.group(1)).stem)
    return found


def targets(path):
    """{function name: [lines]} from saved `quick_diff.py --targets` output."""
    out, name = {}, None
    if path is None:
        return out
    for l in open(path, encoding='utf-8', errors='replace'):
        l = l.rstrip('\n')
        if l.startswith('== '):
            name = l.split()[-1]
            out[name] = []
        elif name and l.startswith('target '):
            out[name].append(l)
    return out


def main():
    argv = sys.argv[1:]
    tfile = argv[argv.index('--targets') + 1] if '--targets' in argv else None
    rows = {}
    for l in open(STATUS, encoding='utf-8'):
        m = LINE.match(l.rstrip('\n'))
        if m and 0 < float(m.group(2)) < 100:
            rows[m.group(1)] = (m.group(2), m.group(3))
    src = sources(set(rows))
    land = targets(tfile)
    OUT.mkdir(exist_ok=True)
    best = dict((p.name.split('_')[0], p.name) for p in Path('status/best-raw').glob('0x*.cpp'))
    keep = set()
    for address, (score, note) in sorted(rows.items()):
        if address not in src:
            continue  # not in the build: stuck-SHC-3BB0A8C1.txt covers those
        path, name = src[address]
        f = OUT / ('%s_%s.md' % (address, name))
        keep.add(f.name)
        old = f.read_text(encoding='utf-8') if f.exists() else ''
        tail = old.split(MARK, 1)[1] if MARK in old else '\n\n## Findings\n\n(none written yet)\n'
        head = ['# %s (%s)' % (name, address), '',
                '- Score: **%s%%**' % score,
                '- Source: `%s`' % path]
        if address in best:
            head.append('- Best raw score kept in `status/best-raw/%s` (see its header and README.md there)' % best[address])
        head += ['', '## Status line', '', note or '(empty)', '', '## Reproduce', '', '```sh',
                 'export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt',
                 'B=tools/reimplementation-helper/batch',
                 'python $B/quick_diff.py %s --structural            # diff, kind, delta' % path,
                 'python $B/quick_diff.py %s --sbs                   # side by side with source lines' % path,
                 'python $B/quick_diff.py %s --targets -q            # branches that land elsewhere' % path,
                 '```', '',
                 'A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a',
                 'full build with reccmp counts.', '']
        if name in land and land[name]:
            head += ['## Branches that land on another instruction', '',
                     'The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a',
                     'callee-saved `pop` lands".', '', '```'] + land[name] + ['```', '']
        head += ['Everything below the next line is hand-written and kept when this file is regenerated.', '', MARK]
        f.write_text('\n'.join(head) + tail, encoding='utf-8', newline='\n')
    for f in OUT.glob('0x*.md'):
        if f.name not in keep:
            f.unlink()
    print('%d notes in %s' % (len(keep), OUT))


if __name__ == '__main__':
    main()
