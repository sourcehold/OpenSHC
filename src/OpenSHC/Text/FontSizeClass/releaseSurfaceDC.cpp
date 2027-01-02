#include "../FontSizeClass.func.hpp"

#include "OpenSHC/UI/Drawing/WindowAndDirectDraw.func.hpp"

#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace Text {

#ifdef OPENSHC_CJK
    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x0046A110
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x0046A110
    void FontSizeClass::releaseSurfaceDC()
    {
        DAT_WindowAndDirectDraw.releaseSurfaceDC(this->dc, DAT_TextManagerObject.textSurfaceTarget);
    }
#endif

}
}
