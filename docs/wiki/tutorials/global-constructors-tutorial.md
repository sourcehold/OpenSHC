## Tutorial: real constructors for global objects

This tutorial turns the hand-written "constructor functions" of a class into a real C++ constructor, and lets the
compiler write the small start-up functions that build the game's global objects, the way the original developers'
compiler did.
Most of the work is done by one script.
You do not need to know C++ or assembly to follow it, only how to run commands in a terminal.

This tutorial assumes you finished [Tutorial 0](reimplementation-tutorial-0.md): the repository builds, and
`_original` holds the game files.

### Background: what changes, in one example

The game has a few hundred global objects that exist from the moment the program starts, such as the main menu
(`Menu_MainMenu`).
Before `WinMain` runs, the original program calls a tiny function for each of them that builds the object:

```
0x0059AAA0:  push 0x5E81C8        ; the menu's item list
             mov  ecx, 0xB965F0   ; the global Menu_MainMenu
             call 0x004F4100      ; Menu's constructor
             ret
```

Nobody wrote that function by hand.
The compiler generated it because the original source code defined the global with constructor arguments, roughly
`Menu Menu_MainMenu(MenuItems_MainMenu);`.
Our code base does not do that yet. Instead, it has a hand-written copy of every such function:

```cpp
// FUNCTION: STRONGHOLDCRUSADER 0x0059AAA0
void Init::Constructor_Menu_MainMenu()
{
    MACRO_CALL_MEMBER(UI::Menu_Func::Constructor_Menu, Menu_MainMenu::ptr)(
        DAT_RenderingDefinedData::instance.MenuItems_MainMenu);
}
```

and the constructor itself is an ordinary member function named `Constructor_Menu` that ends with `return this;`.
After this tutorial, `Constructor_Menu` is the real constructor `Menu::Menu(...)`, and the global is defined the way
the original developers wrote it:

```cpp
template <>
OpenSHC::UI::Menu StructResolver::ConstructedInstance<OpenSHC::UI::Menu, Address::SHC_3BB0A8C1_0x00B965F0>::instance(
    OpenSHC::DAT_RenderingDefinedData::instance.MenuItems_MainMenu);

// SYNTHETIC: STRONGHOLDCRUSADER 0x0059AAA0
// `dynamic initializer for 'StructResolver::ConstructedInstance<OpenSHC::UI::Menu,12150256>::instance''
```

The compiler now generates the start-up function itself.
`ConstructedInstance` is used for every global built with constructor arguments. The global's header in `Globals/`
says so in two lines the script adds: one tells every other file not to build its own default-constructed copy, and
the `GLOBAL` marker names `ConstructedInstance`, so reccmp can still find the global. A class whose constructor takes
no arguments keeps the usual `StructResolver::Instance`.
The `SYNTHETIC` comment tells reccmp which function in the original it should be compared with. The long name on its
second line is the name the compiler gives the generated function, and the number in it (`12150256`) is the global's
address `0x00B965F0` written in decimal.

Classes with a destructor have a second tiny function per global. The start-up function registers it with `atexit`,
and it runs when the game quits.
The original code for it was generated too, and the script handles it the same way.

### What the script does for you

`tools/reimplementation-helper/batch/convert_global_ctors.py CLASS` does, for one class:

1. It finds every `Global/Init/*.cpp` that only constructs one global of that class.
2. It looks at the original exe to see which destructor the class had: none, an empty one written in the class, an
   empty one written separately (which the original linker merged into `DoNothing` at 0x00469F10), or a member
   function that does real work and that nothing but the quit-time function calls (for example `freeMemory`), which
   then becomes the destructor.
3. It changes the class header: removes the empty placeholder constructor, renames `Constructor_X` to a real
   constructor, declares the destructor from step 2, and removes the constructor's resolver from the `.func.hpp`.
4. It renames the constructor in its `.cpp` and removes its `return this;`.
5. It rewrites every `Init` file from step 1 into the global's definition plus `SYNTHETIC` comments. It also deletes
   the hand-written destructor functions in `Meta` (or `Init`), with their declarations and resolvers.
6. For globals built with arguments, it adds the `ConstructedInstance` lines to their `Globals/` headers (see the
   background above).

It stops before changing anything if something needs a human, and tells you why (see "When the script stops" below).

### Step 1: start from a clean checkout

Make a new branch from an up-to-date `main`, and make sure nothing is changed yet:

```
git switch main
git pull
git switch -c constructors/Menu
git status
```

`git status` must say `nothing to commit, working tree clean`.
This matters later: everything that changes from now on comes from the script, so you can commit all of it without
sorting through files.
In particular, do not enable resolvers (the `true`/`false` flags in `.func.hpp` and `Globals/*.hpp` files) on this
branch. They are only switched on locally to measure, and are never committed.

### Step 2: pick a class

On the `refactor/global-constructors` branch every class below is converted already. The table is kept as a guide
to the kinds of class you meet; new ones appear when a new `Init` file is reimplemented.

| Class            | Globals | Destructor                  | Notes                                     |
|------------------|--------:|-----------------------------|-------------------------------------------|
| `Menu`           | 108     | none                        |                                           |
| `MenuModal`      | 74      | empty, in the class         |                                           |
| `MenuView`       | 48      | empty, merged into DoNothing| two constructors, one with one argument   |
| `DisplayElement` | 18      | none                        |                                           |
| `Stopwatch`      | 2       | empty, merged into DoNothing|                                           |
| about 40 others  | 1 each  | varies                      | the `...State` classes, `RNG`, `GameCore`… |

Do one class per branch and pull request; that keeps each review small.
Some classes are not possible with the script, for example a class whose quit-time function does real work that the
game also calls elsewhere. The script tells you so in step 3.

### Step 3: ask the script what it would do

Run it with `--dry-run` first. This changes nothing:

```
python tools/reimplementation-helper/batch/convert_global_ctors.py Menu --dry-run
```

It prints one line about the class, then one line per global:

```
Menu (OpenSHC::UI::Menu): 107 globals, destructor: none
  Constructor_Menu_Allies.cpp                        0x0059ABA0
  ...
```

If the first line starts with `STOP:`, read "When the script stops" below and pick another class.

### Step 4: convert

Run the same command without `--dry-run`:

```
python tools/reimplementation-helper/batch/convert_global_ctors.py Menu
```

It ends with `converted N globals` and, if any, a list of things it could not do:

* **"still using the old constructor name, fix by hand"**: other code calls `Constructor_X` while the game runs, not
  only at start-up. These calls must become `new (pointer) X(arguments);` (this builds an `X` at an existing
  address). Ask in the pull request if you are unsure how.
* **"globals without an initializer here"**: globals of this class that are not built at start-up, or that you
  already converted by hand. Usually nothing needs to be done. If one of them fails to compile in the next step, it
  needs its own definition with arguments, like the ones the script wrote.

### Step 5: check that everything still compiles

The class header changed, so any file that uses the class can break, not only the files the script rewrote.
There is no need to check the whole code base, which takes very long. Check the changed files plus every file that
names the class (replace `Menu` with your class, in both places). In Git Bash:

```
{ git diff --name-only main -- "src/OpenSHC/*.cpp"; git grep -l -E "\bMenu\b[^_:]|Constructor_Menu\b" -- "src/OpenSHC/*.cpp"; } | sort -u > check.txt
OPENSHC_SOURCES_LIST=check.txt python tools/reimplementation-helper/batch/syntax_check.py
```

It must end with `ERRORS 0`. Delete `check.txt` afterwards, so it does not get committed.

If it reports `no appropriate default constructor available` for a class holding yours as a member, that class needs
the empty default constructor back (`Menu() {}` in your class's header). The script keeps it already when it can
see such a member, and says `kept the empty default constructor` in step 3.

### Step 6: measure

Put the changed `.cpp` files in your build list, build, and compare with reccmp:

```
git diff --name-only main -- "src/OpenSHC/*.cpp" > cmake/openshc-sources.txt.local
python tools/reimplementation-helper/batch/build_parallel.py
python tools/reimplementation-helper/batch/reccmp_report.py --run pct
python tools/reimplementation-helper/batch/check_generated_functions.py
```

What to expect:

If you changed `src/precomp/StructResolver.h`, delete
`build-RelWithDebInfo/CMakeFiles/OpenSHC.dll.dir/cmake_pch.cxx.pch` first, or the build uses the old version.

* **The constructor** (for example `Menu::Menu` at 0x004F4100) is listed by `reccmp_report.py`. Its "normalized"
  column (the second number) must be **100**, as it was before. The first number can be lower while the data
  resolvers are switched off, because reccmp then cannot name the globals the constructor uses.
* **The generated functions** ("dynamic initializer for ..." and "dynamic atexit destructor for ...") are not
  listed by `reccmp_report.py`; `check_generated_functions.py` checks them. It must end with `0 differ in
  instructions`, for example:

  ```
  354 generated functions: 182 at 100%, 172 differ only in names, 0 differ in instructions
  ```

  "Differ only in names" is fine. reccmp counts a line as different when both sides hold the same instruction but
  name it differently. Three causes are known:
  * the original's `atexit` at 0x0057FA62 has no name on the original side, while ours is called `atexit`;
  * a global or function whose resolver is switched off is shown as a plain number or a `trampoline` in our build;
  * the original linker merged empty destructors into `DoNothing`, and ours does not merge them.

  If it lists functions that differ in instructions, something is wrong. Look at one with
  `reccmp_report.py diff NAME` and ask in the pull request.

### Step 7: commit and open a pull request

Because you started clean (step 1), everything changed belongs to the conversion.
Leave out your local build list:

```
git status
git add src
git commit -m "Real constructor for Menu; compiler-generated global initializers"
git push -u origin constructors/Menu
```

Check `git status` before `git add`: it must list only files under `src/`, plus `cmake/openshc-sources.txt.local`,
which is ignored. If a `.func.hpp` or `Globals/*.hpp` shows a resolver flag changed to `true`, undo that line first.

### When the script stops

| Message | What it means | What to do |
|---|---|---|
| `no Global/Init/*.cpp constructs a X global` | The class has no start-up globals, or the name is misspelled. | Check the spelling (it is case-sensitive). |
| `a X destructor stub does more than return` | The class's destructor really does something. | Not possible with the script. Leave this class for someone who knows C++. |
| `the X globals disagree about their destructor` | Some globals register a destructor and some do not. | Not possible with the script. Report it; it is unusual. |
| `... constructs G, whose declared type is T` | The global is declared with a different type than the class. | Report it; the header in `Globals/` is probably wrong. |
| `Globals/G.hpp has no "using OpenSHC::...::X;"` | The script cannot find the class's full name. | Add the `using` line to that header in the same style as the other globals, then run again. |
| `expected one declaration of ...` | A header has an unusual layout. | Report it, with the message. |

### Results

On the branch, every class with a global initializer in `Init` is converted, except two `void*` globals with no
class and two C runtime objects. Built with the data resolvers on, all 107 functions in the build read 100%, and of
the 471 generated functions 190 read 100% and the other 281 differ only in names.

### Results of the trial run

The steps above were tried on `ViewportRenderState`, `Menu`, `MenuModal` and `MenuView`.
`Menu`'s constructor is the most complex one handled: it walks its item list with two nested loops.

| Function | Before | After |
|---|---|---|
| `Menu::Menu` (0x004F4100) | 100% | 100% |
| `MenuModal::MenuModal` (0x004A9E00) | 100% | 100% |
| `MenuView::MenuView`, both versions (0x004F4020, 0x004F4050) | 100% | 100% |
| `ViewportRenderState::ViewportRenderState` (0x004E1FA0) | 100% | 100% |
| 231 start-up functions (108 `Menu`, 74 `MenuModal`, 48 `MenuView`, 1 `ViewportRenderState`) | hand-written | generated; all found by reccmp |
| 123 atexit destructors (74 `MenuModal`, 48 `MenuView`, 1 `ViewportRenderState`) | hand-written | generated; all found by reccmp |

Of the 354 generated functions, 182 read 100% and the other 172 differ only in names (step 6): none differs in
an instruction.
The constructors read 100% with the data resolvers switched on; with them off, `MenuModal` and `MenuView` read lower
only because the globals they use are unnamed.
`MenuModal` had to keep an empty default constructor, because `MenuModalComposition` holds one as a member and its
original constructor (0x004A9E60) never builds it.
The conversion removed about 4,300 lines of hand-written code.

The generated functions also end up in the same place as in the original: start-up functions in `.text$yc`, atexit
destructors in `.text$yd`, both after all ordinary code.
