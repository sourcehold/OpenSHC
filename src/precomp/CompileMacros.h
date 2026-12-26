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

#endif // COMPILE_MACROS
