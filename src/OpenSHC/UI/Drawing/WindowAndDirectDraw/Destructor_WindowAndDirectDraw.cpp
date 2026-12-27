#include "../WindowAndDirectDraw.func.hpp"

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046F950
        // FUNCTION: STRONGHOLDCRUSADER 0x0046F730
        WindowAndDirectDraw::~WindowAndDirectDraw()
        {
            this->releaseSurfacesAndDirectDraw(TRUE);
            this->drawingReady_0x0 = FALSE;
        }

    }
}
}
