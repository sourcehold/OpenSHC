# The order of the global constructors

The game constructs about 300 global objects before `WinMain` runs, and some of those constructors use what an
earlier one set up. OpenSHC only starts if they run in the original's order. Neither C++ nor the build system
guarantees that order on its own: our build gets it from the order in which the files are linked. Keep that in mind
when changing the source list or the build, and above all when porting the code to another compiler or linker.

## What depends on the order

The original calls its 305 dynamic initializers (the compiler-generated functions that construct a global with a
constructor) in address order. `__cinit` calls them from a table in `.rdata` that runs from `__xc_a` (`0x0059E318`)
to `__xc_z` (`0x0059E7F0`). It holds the 305 sorted by address, after three initializers of the C++ runtime library
(its locks) and before a fourth (its locale). The C runtime's own initializers and terminators follow in separate
tables (`__xi_a` to `__xi_z`, `__xp_a` to `__xp_z`). The destructors the 305 register with `atexit` (170 of them) run
in reverse order at exit.

One dependency that breaks the game when the order changes:

- `DAT_TextureRenderCoreObject`'s initializer (`0x0059C9A0`) runs the `TextureRenderCore` constructor, which
  allocates the image buffers, among them the face bitmaps `bitmapsFaces_0x94`.
- `DAT_GameSynchronyState`'s initializer (`0x0059CCD0`) runs the `GameSynchronyState` constructor. It calls
  `setupSkirmishLobby`, which calls `BitMapState::setBMPFacesToMagenta`, which writes into those face bitmaps.

If `GameSynchronyState` is constructed first, the face bitmaps are still a null pointer and the game crashes during
start-up. Other constructors may depend on each other in ways nobody has found yet, so the safe rule is to keep the
original's order for all of them, not only for this pair.

## Why the language does not help

C++ only says that within one translation unit, globals are initialized in the order of their definitions. Between
translation units the order is unspecified (the "static initialization order fiasco"). Every global in OpenSHC that
needs a dynamic initializer is defined in its own file under `src/OpenSHC/Global/Init`, so their order is entirely up
to the toolchain.

## How MSVC decides it

MSVC puts a pointer to each dynamic initializer of an object file into its `.CRT$XCU` section, in definition order.
The linker merges the `.CRT$XC*` sections of all object files into one table, ordered by the section-name suffix and,
for equal names such as all the `.CRT$XCU` parts, in the order the object files were given to it. At start-up the C
runtime calls the table from `__xc_a` to `__xc_z`. So with MSVC, the order of the constructors is the link order of the
object files.

## How the build keeps the order

- Each file under `src/OpenSHC/Global/Init` carries a `// SYNTHETIC: STRONGHOLDCRUSADER 0x...` marker with the
  original address of its initializer.
- `cmake/openshc-sources.txt` lists every source file in link order: each file at the lowest address among its
  markers. `cmake/generate-openshc-sources.py` writes it; do not sort or edit the list by hand. The configure step runs
  the script with `--check` and warns when the list is out of date.
- CMake links the files in list order. A wrapper unit of `cmake/function-visibility.txt` takes the place of its first
  member, so it does not move the files around it. No file under `Global/Init` is in a wrapper unit.
- A local list in `cmake/openshc-sources.txt.local` replaces the main list. If it holds `Global/Init` files, copy them
  in the order they have in the main list.

reccmp compares functions, not the order of the initializer table, so `cmake/check-init-order.py` checks it after
every link of `OpenSHC.exe`. It reads the table between `__xc_a` and `__xc_z` from the exe, names its entries with the
linker's map file (`build-*/EXE/OpenSHC.map`), and compares their order with the addresses in the `SYNTHETIC`
markers. When two run in the wrong order it names them, fails the build and deletes the exe, so the next build links
and checks again:

```
check-init-order: error: DAT_MapPropertiesState (0x0059CCB0, Constructor_MapPropertiesState.cpp.obj) runs before
DAT_TextureRenderCoreObject (0x0059C9A0, Constructor_TextureRenderingCore.cpp.obj), the original's order is the other
way round
```

It also lists the initializers of our code that have no `SYNTHETIC` marker. The original's table has no slot left
for them, so each is one the original does not have. The usual cause is a class that declares a destructor where the
original's had none: even an empty `~CLASS() {}` is not trivial, so every global of that class gets an initializer
that registers the destructor with `atexit`, where the original's global was only zero-initialized.

## Porting to another compiler or linker

The order is a property of MSVC and its linker, not of the code. Another toolchain may initialize in link order, in
reverse link order, or in an order that depends on its own options (link-time optimisation and section sorting, for
example). Before relying on it, check how that toolchain orders its constructor table (`.init_array` or `.ctors` for
ELF and MinGW). Ways to make the order explicit that do not depend on the linker:

- define the globals with dynamic initializers in one translation unit, in the original's order, which the language
  then guarantees;
- or construct them from one start-up function in that order instead of relying on dynamic initialization;
- or use the toolchain's own priority mechanism, such as `__attribute__((init_priority(N)))` in GCC and Clang, or
  `#pragma init_seg` in MSVC (which only has three levels).

Any of these changes the code the compiler generates for the initializers, so they belong in a port, not in the
build that reccmp compares with the original.
