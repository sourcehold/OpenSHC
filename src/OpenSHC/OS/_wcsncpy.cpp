#include "../OS.func.hpp"

// CRT wcsncpy.c: Microsoft built the runtime optimised for size (inc/dec, one shared epilogue), so this
// file only matches with that setting.
#pragma optimize("s", on)

namespace OpenSHC {

// FUNCTION: STRONGHOLDCRUSADER 0x00580A1D
wchar_t* OS::_wcsncpy(wchar_t* _Dest, wchar_t* _Source, size_t _Count)
{
    wchar_t* start = _Dest;
    for (; _Count && (*_Dest++ = *_Source++);) {
        _Count--;
    }
    if (_Count) {
        for (; --_Count;) {
            *_Dest++ = L'\0';
        }
    }
    return start;
}

}
