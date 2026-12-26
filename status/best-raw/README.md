# Best raw scores kept

When a function takes a structurally closer form that reccmp scores lower (kind up or delta down, raw down), the
source with the best raw score is kept here, so it is not lost if the structural path does not lead to 100%.

- One file per function: `<address>_<name>.cpp`, the whole source file at its best raw score, with a header naming
  the score, the commit it is from, its original path and the commit that replaced it.
- The function's status line keeps that best number with `(counted: <current> since <change>, ...)`.
- Nothing here is built or scored: the build compiles only `cmake/openshc-sources.txt` and reccmp reads only `src/`.
- To compare: copy the file back over its original path (dropping the header), build, and run reccmp.
- When the current form beats the kept score, delete the file and the `(counted: ...)` note.
