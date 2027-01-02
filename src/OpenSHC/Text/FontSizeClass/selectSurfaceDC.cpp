#include "../FontSizeClass.func.hpp"

#include "OpenSHC/UI/Drawing/WindowAndDirectDraw.func.hpp"

#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace Text {

#ifdef OPENSHC_CJK
    // Keeps the device context for getCharWidthInSurfaceDC, which measures one character after the other
    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x0046A0F0
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x0046A0F0
    void FontSizeClass::selectSurfaceDC()
    {
        this->dc = DAT_WindowAndDirectDraw.getSurfaceDC(DAT_TextManagerObject.textSurfaceTarget);
    }
#endif

}
}
