#!/usr/bin/env bash
# usage: run.sh SOURCE MODES... - compile SOURCE (a file in this folder) once per MODE (-DMODE=N) with the bundled cl
# at /O2 /Ob1, normalise each listing (norm.py: global names folded) and diff every mode against the first one.
# Output goes to build-RelWithDebInfo/data-probes.
export MSYS2_ARG_CONV_EXCL="*"
here="$(cd "$(dirname "$0")" && pwd)"
root="$(cd "$here/../../.." && pwd)"
TC="$root/MSVC1400-SP1"
out="$root/build-RelWithDebInfo/data-probes"
mkdir -p "$out"
export PATH="$TC/VC/bin:$TC/Common7/IDE:$PATH"
export INCLUDE="$(cygpath -w "$TC/VC/include")"
src=$1; shift
base=${src%.cpp}
cd "$out" || exit 1
for m in "$@"; do
    cl /nologo /c /O2 /Ob1 /GS- /EHsc /DMODE=$m /FAs /Fa$base-m$m.asm /Fo$base-m$m.obj "$(cygpath -w "$here/$src")" \
        > $base-m$m.log || { echo "FAIL $m"; cat $base-m$m.log; }
    python "$(cygpath -w "$here/norm.py")" $base-m$m.asm > $base-m$m.norm
done
first=$1; shift
for m in "$@"; do echo "== MODE $first vs $m"; diff $base-m$first.norm $base-m$m.norm && echo identical; done
