// The OS functions are the C runtime's own: the original links the static runtime of Visual C++ 2005 (LIBCMT), the
// same one this project builds with, and calls its functions directly. So none of them is defined here. Each name the
// game calls through OpenSHC::OS is an alternate name for the runtime function at that address (the linker uses an
// /alternatename only for a symbol nothing defines), and each address is a LIBRARY entry that reccmp pairs with the
// runtime function in our image. The C functions are paired by name: reccmp takes the alternate name as the linker
// symbol of a runtime function it is set for, so `_atexit` would not be found. The pairs were found by searching the
// original for the bytes of our image's runtime functions, with the addresses in their operands masked.
//
// The linker turns to an alternate name only when nothing else is left unresolved, so the runtime function would be
// taken from the library after all the others and lie at the end of the runtime's code. The original calls these
// functions by their own names and has them among the others, so each is also an /include: an ordinary reference of
// this object, resolved with the rest.
//
// The linker takes the runtime functions in the order of these /include directives, which follows the original's
// addresses. The runtime functions the game reaches through the compiler's code or the C++ library's inline code (the
// cookie check, operator new, the exception handler, the 64-bit division, the stream functions) have a bare /include
// at their place among them, so that they are taken in the original's order too.
//
// OSAfterWrite.cpp has the ones behind _write: the original's linker met one more runtime function in between
// (UnusedImports.cpp), and it takes all /include directives of an object before the object's own references.

// The DLL build runs inside the original exe, whose runtime holds the heap, the open files and the locks, so its OS
// functions are the exe's: each jumps to the runtime function at the address of its LIBRARY entry above, which passes
// the arguments on as they came (also those of `...`). operator new and delete are the exe's too, so that memory taken
// on one side can be given back on the other.

#ifdef OPEN_SHC_EXE

// localtime() is an inline function of time.h that calls _localtime64
// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x0057FA1E
// LIBRARY: STRONGHOLDCRUSADER 0x0057F5FE
// _localtime64
#pragma comment(linker, "/alternatename:?_localtime@OS@OpenSHC@@YAPAUtm@@PA_J@Z=__localtime64")
#pragma comment(linker, "/include:__localtime64")

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x0057FA42
// LIBRARY: STRONGHOLDCRUSADER 0x0057F622
// _time64
#pragma comment(linker, "/alternatename:?__time64@OS@OpenSHC@@YA_JPA_J@Z=__time64")
#pragma comment(linker, "/include:__time64")

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x0057FA80
// LIBRARY: STRONGHOLDCRUSADER 0x0057F660
// memset
#pragma comment(linker, "/alternatename:?_memset@OS@OpenSHC@@YAPAXPAXHI@Z=_memset")
#pragma comment(linker, "/include:_memset")

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x0057FAFA
// LIBRARY: STRONGHOLDCRUSADER 0x0057F6DA
// sprintf
#pragma comment(linker, "/alternatename:?_sprintf@OS@OpenSHC@@YAHPADPBDZZ=_sprintf")
#pragma comment(linker, "/include:_sprintf")

#pragma comment(linker, "/include:@__security_check_cookie@4")

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x0057FD0E
// LIBRARY: STRONGHOLDCRUSADER 0x0057F8EE
// _stricmp
#pragma comment(linker, "/alternatename:?__stricmp@OS@OpenSHC@@YAHPBD0@Z=__stricmp")
#pragma comment(linker, "/include:__stricmp")

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x0057FEAF
// LIBRARY: STRONGHOLDCRUSADER 0x0057FA62
// atexit
#pragma comment(linker, "/alternatename:?_atexit@OS@OpenSHC@@YAHP6AXXZ@Z=_atexit")
#pragma comment(linker, "/include:_atexit")

// free(); operator delete jumps to it
// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x0057FEC1
// LIBRARY: STRONGHOLDCRUSADER 0x0057FA74
// free
#pragma comment(linker, "/alternatename:?_free_base@OS@OpenSHC@@YAXPAX@Z=_free")
#pragma comment(linker, "/include:_free")

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x00580066
// LIBRARY: STRONGHOLDCRUSADER 0x0057FC19
// tolower
#pragma comment(linker, "/alternatename:?__tolower@OS@OpenSHC@@YAHH@Z=_tolower")
#pragma comment(linker, "/include:_tolower")

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x005800FF
// LIBRARY: STRONGHOLDCRUSADER 0x0057FCB2
// fclose
#pragma comment(linker, "/alternatename:?_fclose@OS@OpenSHC@@YAHPAU_iobuf@@@Z=_fclose")
#pragma comment(linker, "/include:_fclose")

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x00580417
// LIBRARY: STRONGHOLDCRUSADER 0x0057FFCA
// fread
#pragma comment(linker, "/alternatename:?_fread@OS@OpenSHC@@YAIPAXIIPAU_iobuf@@@Z=_fread")
#pragma comment(linker, "/include:_fread")

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x00580481
// LIBRARY: STRONGHOLDCRUSADER 0x00580034
// malloc
#pragma comment(linker, "/alternatename:?_malloc@OS@OpenSHC@@YAPAXI@Z=_malloc")
#pragma comment(linker, "/include:_malloc")

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x005806DC
// LIBRARY: STRONGHOLDCRUSADER 0x0058028F
// ftell
#pragma comment(linker, "/alternatename:?_ftell@OS@OpenSHC@@YAJPAU_iobuf@@@Z=_ftell")
#pragma comment(linker, "/include:_ftell")

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x005807D1
// LIBRARY: STRONGHOLDCRUSADER 0x00580384
// fseek
#pragma comment(linker, "/alternatename:?_fseek@OS@OpenSHC@@YAHPAU_iobuf@@JK@Z=_fseek")
#pragma comment(linker, "/include:_fseek")

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x0058091A
// LIBRARY: STRONGHOLDCRUSADER 0x005804CD
// fopen
#pragma comment(linker, "/alternatename:?_fopen@OS@OpenSHC@@YAPAU_iobuf@@PBD0@Z=_fopen")
#pragma comment(linker, "/include:_fopen")

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x005809C4
// LIBRARY: STRONGHOLDCRUSADER 0x00580577
// _vswprintf
#pragma comment(linker, "/alternatename:?__vswprintf@OS@OpenSHC@@YAHPA_W0PAD@Z=__vswprintf")
#pragma comment(linker, "/include:__vswprintf")

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x00580B82
// LIBRARY: STRONGHOLDCRUSADER 0x00580735
// fgetwc
#pragma comment(linker, "/alternatename:?_fgetwc@OS@OpenSHC@@YAGPAU_iobuf@@@Z=_fgetwc")
#pragma comment(linker, "/include:_fgetwc")

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x00580BF5
// LIBRARY: STRONGHOLDCRUSADER 0x005807A8
// fwprintf
#pragma comment(linker, "/alternatename:?_fwprintf@OS@OpenSHC@@YAHPAU_iobuf@@PB_WZZ=_fwprintf")
#pragma comment(linker, "/include:_fwprintf")

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x00580DE8
// LIBRARY: STRONGHOLDCRUSADER 0x0058099B
// fwrite
#pragma comment(linker, "/alternatename:?_fwrite@OS@OpenSHC@@YAIPAXIIPAU_iobuf@@@Z=_fwrite")
#pragma comment(linker, "/include:_fwrite")

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x00580E6A
// LIBRARY: STRONGHOLDCRUSADER 0x00580A1D
// wcsncpy
#pragma comment(linker, "/alternatename:?_wcsncpy@OS@OpenSHC@@YAPA_WPA_W0I@Z=_wcsncpy")
#pragma comment(linker, "/include:_wcsncpy")

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x00580FB6
// LIBRARY: STRONGHOLDCRUSADER 0x00580B69
// _wcsicmp
#pragma comment(linker, "/alternatename:?__wcsicmp@OS@OpenSHC@@YAHPB_W0@Z=__wcsicmp")
#pragma comment(linker, "/include:__wcsicmp")

// _wtol(), which _wtoi() below jumps to; the game calls only _wtoi()
// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x00581047
// LIBRARY: STRONGHOLDCRUSADER 0x00580BFA
// _wtol

// _wtoi()
// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x00581058
// LIBRARY: STRONGHOLDCRUSADER 0x00580C0B
// _wtoi
#pragma comment(linker, "/alternatename:?__wtol@OS@OpenSHC@@YAJPB_W@Z=__wtoi")
#pragma comment(linker, "/include:__wtoi")

#pragma comment(linker, "/include:??0exception@std@@QAE@XZ")

#pragma comment(linker, "/include:??_7type_info@@6B@")

// operator delete, which jumps to free()
// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x0058120E SYMBOL
// LIBRARY: STRONGHOLDCRUSADER 0x00580DC1 SYMBOL
// ??3@YAXPAX@Z
#pragma comment(linker, "/alternatename:?_free@OS@OpenSHC@@YAXPAX@Z=??3@YAXPAX@Z")
#pragma comment(linker, "/include:??3@YAXPAX@Z")

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x00581213
// LIBRARY: STRONGHOLDCRUSADER 0x00580DC6
// memcpy_s
#pragma comment(linker, "/alternatename:?_memcpy_s@OS@OpenSHC@@YAHPAXI0I@Z=_memcpy_s")
#pragma comment(linker, "/include:_memcpy_s")

#pragma comment(linker, "/include:_memmove_s")

// operator delete[], which jumps to operator delete
// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x005812E9 SYMBOL
// LIBRARY: STRONGHOLDCRUSADER 0x00580E9C SYMBOL
// ??_V@YAXPAX@Z
#pragma comment(linker, "/alternatename:?_free_cpp@OS@OpenSHC@@YAXPAX@Z=??_V@YAXPAX@Z")
#pragma comment(linker, "/include:??_V@YAXPAX@Z")

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x00581385
// LIBRARY: STRONGHOLDCRUSADER 0x00580F38
// _close
#pragma comment(linker, "/alternatename:?_ucrt_close@OS@OpenSHC@@YAHH@Z=__close")
#pragma comment(linker, "/include:__close")

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x00581A13
// LIBRARY: STRONGHOLDCRUSADER 0x005815C6
// _read
#pragma comment(linker, "/alternatename:?_ucrt_read@OS@OpenSHC@@YAHHPAXI@Z=__read")
#pragma comment(linker, "/include:__read")

// io.h's C++ overload _open(char const*, int, int); the C _open is not linked (/OPT:REF), so it has the name alone
// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x00581B10
// LIBRARY: STRONGHOLDCRUSADER 0x005816C3
// _open
#pragma comment(linker, "/alternatename:?_ucrt_open@OS@OpenSHC@@YAHPBDHH@Z=?_open@@YAHPBDHH@Z")
#pragma comment(linker, "/include:?_open@@YAHPBDHH@Z")

#ifdef UNICODE
// and the wide one, for the language versions' file names
#pragma comment(linker, "/alternatename:?_ucrt_wopen@OS@OpenSHC@@YAHPB_WHH@Z=?_wopen@@YAHPB_WHH@Z")
#pragma comment(linker, "/include:?_wopen@@YAHPB_WHH@Z")
#endif

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x00581B3B
// LIBRARY: STRONGHOLDCRUSADER 0x005816EE
// srand
#pragma comment(linker, "/alternatename:?_srand@OS@OpenSHC@@YAXK@Z=_srand")
#pragma comment(linker, "/include:_srand")

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x00581B48
// LIBRARY: STRONGHOLDCRUSADER 0x005816FB
// rand
#pragma comment(linker, "/alternatename:?_rand@OS@OpenSHC@@YAHXZ=_rand")
#pragma comment(linker, "/include:_rand")

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x00581D38
// LIBRARY: STRONGHOLDCRUSADER 0x005818EB
// _strlwr
#pragma comment(linker, "/alternatename:?__strlwr@OS@OpenSHC@@YAPADPAD@Z=__strlwr")
#ifndef UNICODE
#pragma comment(linker, "/include:__strlwr")
#else
// The language versions do not call it: their linker took its object here (for the _freea that the object brings) and
// dropped the function (/OPT:REF). An unused function's call does the same: this object's references come behind its
// /include directives and the command line's, and UnusedImports.cpp has the /include of _write behind them.
extern "C" char* __cdecl _strlwr(char* string);
char* unusedLowerCase(char* string) { return _strlwr(string); }
#endif

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x005823BC
// LIBRARY: STRONGHOLDCRUSADER 0x00581F6F
// _write
#pragma comment(linker, "/alternatename:?_ucrt_write@OS@OpenSHC@@YAHHPBXI@Z=__write")
#ifndef UNICODE
#pragma comment(linker, "/include:__write")
#endif

#endif

#ifdef OPEN_SHC_DLL

#include "OpenSHC/OS.hpp"

// The inline assembler takes no qualified name, so the Address enumerators are named unqualified
using namespace Address;

// The body of a __declspec(naked) function that jumps to the exe's runtime function at ADDRESS
#define OS_EXE_JUMP(ADDRESS) __asm mov eax, ADDRESS __asm jmp eax

namespace OpenSHC {
namespace OS {

    // _localtime64
    __declspec(naked) tm* __cdecl _localtime(time_t* _Time) { OS_EXE_JUMP(SHC_3BB0A8C1_0x0057F5FE) }

    // _time64
    __declspec(naked) __time64_t __cdecl __time64(__time64_t* _Time) { OS_EXE_JUMP(SHC_3BB0A8C1_0x0057F622) }

    // memset
    __declspec(naked) void* __cdecl _memset(void* _Dst, int _Val, size_t _Size) { OS_EXE_JUMP(SHC_3BB0A8C1_0x0057F660) }

    // sprintf
    __declspec(naked) int __cdecl _sprintf(char* _Dest, char const* _Format, ...)
    {
        OS_EXE_JUMP(SHC_3BB0A8C1_0x0057F6DA)
    }

    // _stricmp
    __declspec(naked) int __cdecl __stricmp(char const* _Str1, char const* _Str2)
    {
        OS_EXE_JUMP(SHC_3BB0A8C1_0x0057F8EE)
    }

    // atexit
    __declspec(naked) int __cdecl _atexit(_atexit_t* param_1) { OS_EXE_JUMP(SHC_3BB0A8C1_0x0057FA62) }

    // free
    __declspec(naked) void __cdecl _free_base(void* _Memory) { OS_EXE_JUMP(SHC_3BB0A8C1_0x0057FA74) }

    // tolower
    __declspec(naked) int __cdecl __tolower(int _C) { OS_EXE_JUMP(SHC_3BB0A8C1_0x0057FC19) }

    // fclose
    __declspec(naked) int __cdecl _fclose(FILE* _File) { OS_EXE_JUMP(SHC_3BB0A8C1_0x0057FCB2) }

    // fread
    __declspec(naked) size_t __cdecl _fread(void* dstBuffer, size_t elSize, size_t count, FILE* file)
    {
        OS_EXE_JUMP(SHC_3BB0A8C1_0x0057FFCA)
    }

    // malloc
    __declspec(naked) void* __cdecl _malloc(size_t _Size) { OS_EXE_JUMP(SHC_3BB0A8C1_0x00580034) }

    // ftell
    __declspec(naked) long __cdecl _ftell(FILE* _File) { OS_EXE_JUMP(SHC_3BB0A8C1_0x0058028F) }

    // fseek
    __declspec(naked) int __cdecl _fseek(FILE* _File, long _Offset, DWORD _Origin)
    {
        OS_EXE_JUMP(SHC_3BB0A8C1_0x00580384)
    }

    // fopen
    __declspec(naked) FILE* __cdecl _fopen(char const* _Filename, char const* _Mode)
    {
        OS_EXE_JUMP(SHC_3BB0A8C1_0x005804CD)
    }

    // _vswprintf
    __declspec(naked) int __cdecl __vswprintf(wchar_t* _Dest, wchar_t* _Format, va_list _Args)
    {
        OS_EXE_JUMP(SHC_3BB0A8C1_0x00580577)
    }

    // fgetwc
    __declspec(naked) wint_t __cdecl _fgetwc(FILE* _File) { OS_EXE_JUMP(SHC_3BB0A8C1_0x00580735) }

    // fwprintf
    __declspec(naked) int __cdecl _fwprintf(FILE* param_1, wchar_t const* param_2, ...)
    {
        OS_EXE_JUMP(SHC_3BB0A8C1_0x005807A8)
    }

    // fwrite
    __declspec(naked) size_t __cdecl _fwrite(void* _Str, size_t _Size, size_t _Count, FILE* _File)
    {
        OS_EXE_JUMP(SHC_3BB0A8C1_0x0058099B)
    }

    // wcsncpy
    __declspec(naked) wchar_t* __cdecl _wcsncpy(wchar_t* _Dest, wchar_t* _Source, size_t _Count)
    {
        OS_EXE_JUMP(SHC_3BB0A8C1_0x00580A1D)
    }

    // _wcsicmp
    __declspec(naked) int __cdecl __wcsicmp(wchar_t const* _Str1, wchar_t const* _Str2)
    {
        OS_EXE_JUMP(SHC_3BB0A8C1_0x00580B69)
    }

    // _wtoi
    __declspec(naked) long __cdecl __wtol(wchar_t const* wideStr) { OS_EXE_JUMP(SHC_3BB0A8C1_0x00580C0B) }

    // ??3@YAXPAX@Z
    __declspec(naked) void __cdecl _free(void* _Memory) { OS_EXE_JUMP(SHC_3BB0A8C1_0x00580DC1) }

    // memcpy_s
    __declspec(naked) errno_t __cdecl _memcpy_s(void* _Dst, rsize_t _DstSize, void* _Src, rsize_t _MaxCount)
    {
        OS_EXE_JUMP(SHC_3BB0A8C1_0x00580DC6)
    }

    // ??_V@YAXPAX@Z
    __declspec(naked) void __cdecl _free_cpp(void* _Memory) { OS_EXE_JUMP(SHC_3BB0A8C1_0x00580E9C) }

    // _close
    __declspec(naked) int __cdecl _ucrt_close(int fileDescriptor) { OS_EXE_JUMP(SHC_3BB0A8C1_0x00580F38) }

    // _read
    __declspec(naked) int __cdecl _ucrt_read(int fileDescriptor, void* destination, size_t size)
    {
        OS_EXE_JUMP(SHC_3BB0A8C1_0x005815C6)
    }

    // _open
    __declspec(naked) int __cdecl _ucrt_open(char const* _Filename, int _OpenFlag, int _PMode)
    {
        OS_EXE_JUMP(SHC_3BB0A8C1_0x005816C3)
    }

    // srand
    __declspec(naked) void __cdecl _srand(ulong param_1) { OS_EXE_JUMP(SHC_3BB0A8C1_0x005816EE) }

    // rand
    __declspec(naked) int __cdecl _rand() { OS_EXE_JUMP(SHC_3BB0A8C1_0x005816FB) }

    // _strlwr
    __declspec(naked) char* __cdecl __strlwr(char* string) { OS_EXE_JUMP(SHC_3BB0A8C1_0x005818EB) }

    // _write
    __declspec(naked) int __cdecl _ucrt_write(int fileDescriptor, void const* src, uint size)
    {
        OS_EXE_JUMP(SHC_3BB0A8C1_0x00581F6F)
    }

    // memcpy
    __declspec(naked) void* __cdecl _memcpy(void* _Dst, void* _Src, size_t _Size)
    {
        OS_EXE_JUMP(SHC_3BB0A8C1_0x00582050)
    }

    // toupper
    __declspec(naked) int __cdecl __toupper(int _C) { OS_EXE_JUMP(SHC_3BB0A8C1_0x005824CD) }

    // _tell
    __declspec(naked) int __cdecl _ucrt_tell(int handle) { OS_EXE_JUMP(SHC_3BB0A8C1_0x005826FB) }

    // _lseek
    __declspec(naked) int __cdecl _ucrt_lseek(int fileDescriptor, long lDistanceToMove, DWORD moveMethod)
    {
        OS_EXE_JUMP(SHC_3BB0A8C1_0x0058277E)
    }

    // _strnicmp
    __declspec(naked) int __cdecl __strnicmp(char const* _Str1, char const* _Str2, size_t _MaxCount)
    {
        OS_EXE_JUMP(SHC_3BB0A8C1_0x005835BB)
    }

    // memmove
    __declspec(naked) void* __cdecl _memmove(void* _Dst, void* _Src, size_t _Size)
    {
        OS_EXE_JUMP(SHC_3BB0A8C1_0x00583760)
    }

    // exit
    __declspec(naked) __declspec(noreturn) void __cdecl _exit(int _Code) { OS_EXE_JUMP(SHC_3BB0A8C1_0x00583D55) }

} // namespace OS
} // namespace OpenSHC

// operator new
__declspec(naked) void* __cdecl operator new(size_t _Size) { OS_EXE_JUMP(SHC_3BB0A8C1_0x00582647) }

// operator delete
__declspec(naked) void __cdecl operator delete(void* _Memory) { OS_EXE_JUMP(SHC_3BB0A8C1_0x00580DC1) }

// operator delete[]
__declspec(naked) void __cdecl operator delete[](void* _Memory) { OS_EXE_JUMP(SHC_3BB0A8C1_0x00580E9C) }

#endif

#ifdef _DEBUG

// Some functions take the address of a local in an `if (false)`, so that it lies in memory as in the original. The
// optimised builds drop the call; the Debug build (/Od) keeps it and needs a function to link.
void keepInMemory(int*) {}
void keepInMemory(short* const*) {}

#endif
