#include "../FontSizeClass.func.hpp"

#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"

#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"

namespace OpenSHC {
namespace Text {

    // The language versions have wide text and no copy of this (FontSizeClass.hpp)
#ifndef UNICODE
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00471890
    // FUNCTION: STRONGHOLDCRUSADER 0x00471670
    dword FontSizeClass::getWideCharWidth(WCHAR wChar)
    {
        return this->getCharAdvanceWidth(DAT_WideCharMultiByteState.singleWideCharToMultiByte(wChar));
    }
#endif

}
}
