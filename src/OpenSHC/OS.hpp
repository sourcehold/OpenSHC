/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/OS.hpp'
*/

#pragma once

#include "OpenSHC/OS/_atexit_t.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "crtdefs.h"
#include "fcntl.h"
#include "guiddef.h"
#include "mbstring.h"
#include "stdio.h"
#include "sys/stat.h"
#include "time.h"
#include "vadefs.h"
namespace OpenSHC {
namespace OS {

    using OpenSHC::OS::_atexit_t;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    int* __cdecl basic_ofstream_write(void* param_1, uint param_2);

    BOOLEnum __cdecl isEqualGUID(GUID const* param_1, GUID const* param_2);

    tm* __cdecl _localtime(time_t* _Time);

    __time64_t __cdecl __time64(__time64_t* _Time);

    void* __cdecl _memset(void* _Dst, int _Val, size_t _Size);

    int __cdecl _sprintf(char* _Dest, char const* _Format, ...);

    int __cdecl __stricmp(char const* _Str1, char const* _Str2) throw();

    int __cdecl _atexit(_atexit_t* param_1);

    void __cdecl _free_base(void* _Memory);

    int __cdecl __tolower(int _C);

    int __cdecl _fclose(FILE* _File);

    size_t __cdecl _fread(void* dstBuffer, size_t elSize, size_t count, FILE* file);

    void* __cdecl _malloc(size_t _Size);

    long __cdecl _ftell(FILE* _File);

    int __cdecl _fseek(FILE* _File, long _Offset, DWORD _Origin);

    FILE* __cdecl _fopen(char const* _Filename, char const* _Mode);

    int __cdecl __vswprintf(wchar_t* _Dest, wchar_t* _Format, va_list _Args);

    wint_t __cdecl _fgetwc(FILE* _File);

    int __cdecl _fwprintf(FILE* param_1, wchar_t const* param_2, ...);

    size_t __cdecl _fwrite(void* _Str, size_t _Size, size_t _Count, FILE* _File);

    wchar_t* __cdecl _wcsncpy(wchar_t* _Dest, wchar_t* _Source, size_t _Count);

    int __cdecl __wcsicmp(wchar_t const* _Str1, wchar_t const* _Str2) throw();

    long __cdecl __wtol(wchar_t const* wideStr);

    void __cdecl _free(void* _Memory);

    errno_t __cdecl _memcpy_s(void* _Dst, rsize_t _DstSize, void* _Src, rsize_t _MaxCount);

    void __cdecl _free_cpp(void* _Memory);

    int __cdecl _ucrt_close(int fileDescriptor);

    int __cdecl _ucrt_read(int fileDescriptor, void* destination, size_t size);

    int __cdecl _ucrt_open(char const* _Filename, int _OpenFlag, int _PMode);

#ifdef UNICODE
    int __cdecl _ucrt_wopen(wchar_t const* _Filename, int _OpenFlag, int _PMode);

    FILE* __cdecl _wfopen(wchar_t const* _Filename, wchar_t const* _Mode);
#endif

    void __cdecl _srand(ulong param_1);

    int __cdecl _rand();

    char* __cdecl __strlwr(char* string);

    int __cdecl _ucrt_write(int fileDescriptor, void const* src, uint size);

    void* __cdecl _memcpy(void* _Dst, void* _Src, size_t _Size);

    int __cdecl __toupper(int _C) throw();

    int __cdecl _ucrt_tell(int handle);

    int __cdecl _ucrt_lseek(int fileDescriptor, long lDistanceToMove, DWORD moveMethod);

    int __cdecl __strnicmp(char const* _Str1, char const* _Str2, size_t _MaxCount);

    void* __cdecl _memmove(void* _Dst, void* _Src, size_t _Size);

    __declspec(noreturn) void __cdecl _exit(int _Code);

} // namespace OS
} // namespace OpenSHC
