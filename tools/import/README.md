# Import tools

The tools listed in this directory are for importing a Ghidra program into src/OpenSHC as C++ header files.

## Usage

0. Install the dependencies and set `GHIDRA_INSTALL_DIR` to your Ghidra installation (needed by pyghidra):

    ```py
    python -m pip install -r requirements.txt
    ```


1. Export the program from Ghidra as a .gzf (File > Export Program..., format "Ghidra Zip File") to `Stronghold Crusader.exe.gzf`.
2. Execute the following from PowerShell to cleanly convert the .gzf file into header files:

    ```pwsh
    & .\tools\import\reimport-ghidra.ps1 -OverwriteAll $true
    ```

Use `-Gzf "path/to/gzf/file.gzf"` to read a different .gzf file.

> By default, all .hpp files are backed up to the tmp\backup\ folder.

### Constructors and destructors of global objects

When reading a .gzf, the importer also reads the compiler-generated initializers in `Global::Init` and the atexit
destructors they register (see [the global constructors tutorial](../../docs/wiki/tutorials/global-constructors-tutorial.md)).
From those it writes, for every class with a global instance, a real constructor in place of `Constructor_X` and the
destructor the original registered. Ghidra itself keeps the `Constructor_X` names.

Some classes get less than that:

- A class with a global instance for which the original has no initializer gets no destructor. Even an empty one would
  be registered with atexit, by an initializer. The importer finds these classes itself.
- The classes in `aggregate_classes` in `ghidra-importer.py` get no constructor, destructor or assignment operator. The
  original has arrays of them inside other classes, and any of those would make MSVC add calls the original lacks.

The generated initializers and atexit destructors are left out of `Init.hpp` and `Meta.hpp` (and their `.func.hpp`):
the compiler writes them, so there is nothing to declare or resolve. Only the ones still written by hand, such as
`Constructor_CRelated`, remain. Pass `--no-omit-synthetic-functions` to `ghidra-importer.py` to declare them all. A
SARIF export has no instructions, so with `-Sarif` the constructors come out as ordinary `Constructor_X` methods.

### What the importer adds to Ghidra's data

Some declarations need something Ghidra cannot store. `ghidra-importer.py` holds those: `function_overrides` (`const`
parameters, `throw()`, `__declspec(noreturn)`), `const_globals`, `omit_varargs`, and the changes to single headers in
`write_patches`, which logs a warning when a header no longer has the text it looks for. The files in
`injected-headers` are copied as they are. `reimport-ghidra.ps1` leaves the string headers and the `*Constants.hpp`
headers alone, because they do not come from Ghidra.

## Usage with a .sarif

The headers can also be generated from a SARIF export of the program, which is slower (about ten minutes instead of
about half a minute) but gives the same header files.

1. Export Data, Functions, and Symbols from Ghidra to a .sarif file, or generate it from the .gzf with
   `python .\tools\import\gzftosarif.py --gzf "Stronghold Crusader.exe.gzf" --sarif "Stronghold Crusader.exe.sarif"`.
2. Execute the following from PowerShell:

```pwsh
 & .\tools\import\reimport-ghidra.ps1 -ClearCache $true -OverwriteAll $true -Sarif "path/to/sarif/file.sarif"
```

> When the .sarif file has not changed between calls of this script, use `-ClearCache $false` to speed up the conversion.

## Porting header changes from pull requests into Ghidra

PRs edit the generated headers by hand, and those edits are lost on the next export unless they are made in Ghidra
too. `github-ghidra-diffs.ps1` lists them per PR (ready PRs first, then drafts), skipping what the working tree
already has:

```pwsh
& .\tools\import\github-ghidra-diffs.ps1              # all open PRs into main
& .\tools\import\github-ghidra-diffs.ps1 -Pr 528      # one PR (add -NoColor when saving to a file)
```

Make the listed changes in Ghidra, export the headers, re-run the script until the PR shows no todo, then
`git add src/OpenSHC` and `git commit -m "upstream ghidra changes for pr #528"`.
