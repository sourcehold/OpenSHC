// disable deprecation warnings, since we use the old calls on purpose
#pragma warning(disable : 4996)

#include "../OS.func.hpp"

#include "float.h"
#include "io.h"

// NOTE: Activating them in DLL mode currently results in heap corruption

namespace OpenSHC {
namespace OS {

    // STUB: STRONGHOLDCRUSADER 0x0047C5D0
    BOOLEnum isEqualGUID(GUID* param_1, GUID* param_2)
    {
        return static_cast<BOOLEnum>(IsEqualGUID(*param_1, *param_2));
    }

    // Very likely just default function call, using time64_t and localtime64 behind
    // STUB: STRONGHOLDCRUSADER 0x0057F5FE
    tm* _localtime(time_t* _Time) { return localtime(_Time); }

    // STUB: STRONGHOLDCRUSADER 0x0057F622
    __time64_t __time64(__time64_t* _Time) { return _time64(_Time); }

    // STUB: STRONGHOLDCRUSADER 0x0057F660
    void* _memset(void* _Dst, int _Val, size_t _Size) { return memset(_Dst, _Val, _Size); }

    // STUB: STRONGHOLDCRUSADER 0x0057F6DA
    int _sprintf(char* _Dest, char const* _Format, ...)
    {
        // needed for proxy
        va_list args;
        va_start(args, _Format);
        int result = vsprintf(_Dest, _Format, args);
        va_end(args);
        return result;
    }

    // STUB: STRONGHOLDCRUSADER 0x0057F8EE
    int __stricmp(char const* _Str1, char const* _Str2) { return _stricmp(_Str1, _Str2); }

    // STUB: STRONGHOLDCRUSADER 0x0057FA62
    int _atexit(_atexit_t* param_1) { return atexit(param_1); }

    // This seems to be the games main free function
    // STUB: STRONGHOLDCRUSADER 0x0057FA74
    void _free_base(void* _Memory) { free(_Memory); }

    // STUB: STRONGHOLDCRUSADER 0x0057FC19
    int __tolower(int _C) { return tolower(_C); };

    // STUB: STRONGHOLDCRUSADER 0x0057FCB2
    int _fclose(FILE* _File) { return fclose(_File); }

    // STUB: STRONGHOLDCRUSADER 0x0057FFCA
    size_t _fread(void* dstBuffer, size_t elSize, size_t count, FILE* file)
    {
        return fread(dstBuffer, elSize, count, file);
    }

    // STUB: STRONGHOLDCRUSADER 0x00580034
    void* _malloc(size_t _Size) { return malloc(_Size); }

    // STUB: STRONGHOLDCRUSADER 0x0058028F
    long _ftell(FILE* _File) { return ftell(_File); }

    // STUB: STRONGHOLDCRUSADER 0x00580384
    int _fseek(FILE* _File, long _Offset, DWORD _Origin) { return fseek(_File, _Offset, _Origin); }

    // STUB: STRONGHOLDCRUSADER 0x005804CD
    FILE* _fopen(char const* _Filename, char const* _Mode) { return fopen(_Filename, _Mode); }

    // STUB: STRONGHOLDCRUSADER 0x00580577
    int __vswprintf(wchar_t* _Dest, wchar_t* _Format, va_list _Args) { return _vswprintf(_Dest, _Format, _Args); }

    // STUB: STRONGHOLDCRUSADER 0x00580735
    wint_t _fgetwc(FILE* _File) { return fgetwc(_File); }

    // STUB: STRONGHOLDCRUSADER 0x0058099B
    size_t _fwrite(void* _Str, size_t _Size, size_t _Count, FILE* _File) { return fwrite(_Str, _Size, _Count, _File); }

    // STUB: STRONGHOLDCRUSADER 0x00580A1D
    wchar_t* _wcsncpy(wchar_t* _Dest, wchar_t* _Source, size_t _Count) { return wcsncpy(_Dest, _Source, _Count); }

    // STUB: STRONGHOLDCRUSADER 0x00580B69
    int __wcsicmp(wchar_t const* _Str1, wchar_t const* _Str2) { return _wcsicmp(_Str1, _Str2); }

    // Only jumps to _free in game version
    // STUB: STRONGHOLDCRUSADER 0x00580DC1
    void _free(void* _Memory) { free(_Memory); }

    // STUB: STRONGHOLDCRUSADER 0x00580DC6
    errno_t _memcpy_s(void* _Dst, rsize_t _DstSize, void* _Src, rsize_t _MaxCount)
    {
        return memcpy_s(_Dst, _DstSize, _Src, _MaxCount);
    }

    // Only jumps to _free
    // STUB: STRONGHOLDCRUSADER 0x00580E9C
    void _free_cpp(void* _Memory) { free(_Memory); }

    // STUB: STRONGHOLDCRUSADER 0x00580F38
    int _ucrt_close(int fileDescriptor) { return _close(fileDescriptor); }

    // STUB: STRONGHOLDCRUSADER 0x005815C6
    int _ucrt_read(int fileDescriptor, void* destination, size_t size)
    {
        return _read(fileDescriptor, destination, size);
    }

    // STUB: STRONGHOLDCRUSADER 0x005816C3
    int _ucrt_open(char const* _Filename, int _OpenFlag, int _PMode) { return _open(_Filename, _OpenFlag, _PMode); }

    // STUB: STRONGHOLDCRUSADER 0x005816FB
    int _rand() { return rand(); }

    // STUB: STRONGHOLDCRUSADER 0x005818EB
    char* __strlwr(char* string) { return _strlwr(string); }

    // STUB: STRONGHOLDCRUSADER 0x00581F6F
    int _ucrt_write(int fileDescriptor, void const* src, uint size) { return _write(fileDescriptor, src, size); }

    // STUB: STRONGHOLDCRUSADER 0x00582050
    void* _memcpy(void* _Dst, void* _Src, size_t _Size) { return memcpy(_Dst, _Src, _Size); }

    // STUB: STRONGHOLDCRUSADER 0x005824CD
    int __toupper(int _C) { return toupper(_C); }

    // STUB: STRONGHOLDCRUSADER 0x005826FB
    int _ucrt_tell(int handle) { return _tell(handle); }

    // STUB: STRONGHOLDCRUSADER 0x0058277E
    int _ucrt_lseek(int fileDescriptor, long lDistanceToMove, DWORD moveMethod)
    {
        return _lseek(fileDescriptor, lDistanceToMove, moveMethod);
    }

    // STUB: STRONGHOLDCRUSADER 0x005835BB
    int __strnicmp(char const* _Str1, char const* _Str2, size_t _MaxCount)
    {
        return _strnicmp(_Str1, _Str2, _MaxCount);
    }

    // STUB: STRONGHOLDCRUSADER 0x00583760
    void* _memmove(void* _Dst, void* _Src, size_t _Size) { return memmove(_Dst, _Src, _Size); }

    // STUB: STRONGHOLDCRUSADER 0x00583D55
    void _exit(int _Code) { exit(_Code); }

    // STUB: STRONGHOLDCRUSADER 0x005807A8
    int _fwprintf(FILE* stream, wchar_t const* format, ...)
    {
        // needed for proxy
        va_list args;
        va_start(args, format);
        int result = vfwprintf(stream, format, args);
        va_end(args);
        return result;
    }

    // STUB: STRONGHOLDCRUSADER 0x00580C0B
    long __wtol(wchar_t const* str) { return _wtol(str); }

}
}
