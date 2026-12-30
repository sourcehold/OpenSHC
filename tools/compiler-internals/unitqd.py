"""unitqd.py SOURCE.cpp [VARIANT.cpp] [quick_diff flags...]: quick_diff of SOURCE's function compiled inside its unit,
with VARIANT's text in place of SOURCE (default: SOURCE itself). Run from the worktree root."""
import os, re, subprocess, sys
from pathlib import Path
sys.path.insert(0, 'tools/reimplementation-helper/batch')
import unit_variants as uv
import common
args = sys.argv[1:]
source = args.pop(0)
variant = args.pop(0) if args and not args[0].startswith('-') else source
marker = uv.MARKER_RE.search(common.read_text(source)).group(0)
unit_text, include_line = uv.find_unit(source)
tag = re.sub(r'\W', '_', Path(source).stem) + '_' + str(os.getpid())
work = common.TMP / 'unitqd'
work.mkdir(parents=True, exist_ok=True)
path = uv.wrapper(tag, Path(variant), source, unit_text, include_line, marker, work)
env = dict(os.environ, QD_OUT='uqd_' + tag)
r = subprocess.run([sys.executable, 'tools/reimplementation-helper/batch/quick_diff.py', str(path.resolve())] + args, env=env)
sys.exit(r.returncode)
