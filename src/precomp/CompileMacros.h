#ifndef COMPILE_MACROS
#define COMPILE_MACROS

// fail if none or both are defined
#if !defined(OPEN_SHC_DLL) && !defined(OPEN_SHC_EXE)
#error "Either OPEN_SHC_DLL or OPEN_SHC_EXE must be defined!"
#elif defined(OPEN_SHC_DLL) && defined(OPEN_SHC_EXE)
#error "Only one of OPEN_SHC_DLL or OPEN_SHC_EXE can be defined!"
#endif

// The definition of a header function of cmake/function-visibility.txt: one the original defined in a header. Release
// builds #include its .cpp into every unit that sees it, so it must be `inline` there. Without the units (Debug
// builds) every .cpp is its own translation unit, an `inline` body that no function of its own file uses is never
// emitted, and the callers would not link; the .cpp then gives an ordinary definition.
#ifdef OPENSHC_FUNCTION_VISIBILITY_UNITS
#define HEADER_INLINE inline
#else
#define HEADER_INLINE
#endif

// The section for constants that nothing reads and the original does not have, but the compiler emits. In the Original
// preset the linker drops them: it takes no section named .debug into the exe. With /DEBUG that name gives an exe
// mt.exe cannot add the manifest to, so in other builds they go to the end of .rdata, where they move nothing.
#ifdef OPENSHC_ORIGINAL_LAYOUT
#define UNUSED_CONSTANTS_SECTION ".debug$z"
#else
#define UNUSED_CONSTANTS_SECTION ".edata$z"
#endif

// Match-driven code: these macros change nothing about what the code does, only which registers and stack slots the
// compiler picks. The original source surely looked different there; it used a variable more often than the machine
// code still shows, and we can only guess how. Once the exe no longer has to match, each use can be replaced by its
// statements.

// IDENTICAL_ARMS_N(test, ..., statements) runs the statements whatever the N - 1 tests say: each of the N arms is the
// same. The compiler merges the arms and drops the tests, but only after it has handed out the registers, so up to then
// every test and every arm counts as a use of its variables.
#define IDENTICAL_ARMS_2(test1, ...)                                                                                   \
    if (test1) {                                                                                                       \
        __VA_ARGS__;                                                                                                   \
    } else {                                                                                                           \
        __VA_ARGS__;                                                                                                   \
    }
#define IDENTICAL_ARMS_3(test1, test2, ...)                                                                            \
    if (test1) {                                                                                                       \
        __VA_ARGS__;                                                                                                   \
    } else                                                                                                             \
        IDENTICAL_ARMS_2(test2, __VA_ARGS__)
#define IDENTICAL_ARMS_4(test1, test2, test3, ...)                                                                     \
    if (test1) {                                                                                                       \
        __VA_ARGS__;                                                                                                   \
    } else                                                                                                             \
        IDENTICAL_ARMS_3(test2, test3, __VA_ARGS__)
#define IDENTICAL_ARMS_5(test1, test2, test3, test4, ...)                                                              \
    if (test1) {                                                                                                       \
        __VA_ARGS__;                                                                                                   \
    } else                                                                                                             \
        IDENTICAL_ARMS_4(test2, test3, test4, __VA_ARGS__)
#define IDENTICAL_ARMS_6(test1, test2, test3, test4, test5, ...)                                                       \
    if (test1) {                                                                                                       \
        __VA_ARGS__;                                                                                                   \
    } else                                                                                                             \
        IDENTICAL_ARMS_5(test2, test3, test4, test5, __VA_ARGS__)

// KEEP_ALIVE(value, statements) runs the statements and gives `value` two more uses there: it stays in its register up
// to this place, and it is served earlier when the registers are handed out.
#define KEEP_ALIVE(value, ...) IDENTICAL_ARMS_3((value) > 12345678, (value) > 87654321, __VA_ARGS__)

// The variable in its place in memory: the compiler has to read or write it there, instead of using a copy it still has
// in a register or a constant it knows.
#define IN_MEMORY(type, variable) (*(type volatile*)&(variable))

#endif // COMPILE_MACROS
