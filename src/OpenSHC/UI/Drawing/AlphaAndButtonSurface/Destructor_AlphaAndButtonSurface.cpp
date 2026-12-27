#include "../AlphaAndButtonSurface.func.hpp"

#include "OpenSHC/OS.func.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004631F0
        // FUNCTION: STRONGHOLDCRUSADER 0x0045D0B0
        AlphaAndButtonSurface::~AlphaAndButtonSurface()
        {
            if (this->surfacePtr != NULL) {
                OpenSHC::OS::_free_base(this->surfacePtr);
            }
        }

    }
}
}
