#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/UI/Drawing/AlphaAndButtonSurface.func.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADER 0x0045D0B0
        AlphaAndButtonSurface::~AlphaAndButtonSurface()
        {
            if (this->surfacePtr != NULL) {
                MACRO_CALL(OpenSHC::OS_Func::_free_base)(this->surfacePtr);
            }
        }

    }
}
}
