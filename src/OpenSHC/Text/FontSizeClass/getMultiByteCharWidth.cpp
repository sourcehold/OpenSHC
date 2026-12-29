#include "../FontSizeClass.func.hpp"

#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"

#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"

namespace OpenSHC {
namespace Text {

#ifdef UNICODE
    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00472550
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00472550
    int FontSizeClass::getMultiByteCharWidth(char character)
    {
        return this->getCharAdvanceWidth(DAT_WideCharMultiByteState.singleMultiByteToWideChar(character));
    }
#endif

}
}
