# Data probes: what a global's definition does to the code

Small sources compiled by the bundled `cl.exe` (14.00.50727.762, `/O2 /Ob1`) to settle the questions behind
`cmake/data-visibility.txt`. `run.sh SOURCE MODES...` compiles one source per `MODE`, folds every data symbol to `G`
(`norm.py`) and diffs each mode against the first; output lands in `build-RelWithDebInfo/data-probes`.

| probe | modes | result |
|---|---|---|
| `q2.cpp` | 1 `extern` declarations, 2 plain definitions in the TU, 3 the resolver's `Instance` (template static, COMDAT definition), 4 the resolver's `Extern` (declared only) | 1 = 4 identical. 2 and 3 differ from 1 only where a `const` with an initializer is folded (`k` -> 7, `ctab[2]` -> constant; `ctab[i & 3]` still reads memory) and in the dynamic initializer the definition of a class with a constructor emits. |
| `q2b.cpp` | 1 `extern`, 2 definitions, 3 `static` definitions, 4 access through a `T* const` pointer | 1 = 2 = 3 identical (a value is reloaded after an unknown call even for a `static`; an array bound and a `double`'s alignment change nothing). 4 differs: two field loads swap order. |
| `q2c.cpp` | the resolver's `::ptr->` (1) against `(&s)->` (2), a `__declspec(selectany) T* const` (3), a non-template struct with static members (4), `s.` (5) | 1 = 3 = 4 identical; 2 and 5 load the fields in the other order. `convert_globals.py` keeps a `NAME_ptr` for the `::ptr->` sites for that reason. |
| `layout_a.cpp`, `layout_b.cpp` | link with a map (see the write-up) | dynamic initializers go to `.text$yc`, atexit destructors to `.text$yd`; `.data` keeps definition order; `.bss` does not (the compiler's own order); C++ emits no communal data. |
| `wrapper_variants.py` | the span-4 wrapper with its Globals includes and definitions moved | the definitions themselves change nothing; declaring the unit's globals before its functions decides the register choice in `UpdateUnitLossSpeechFeedback`, in any order among themselves. |
