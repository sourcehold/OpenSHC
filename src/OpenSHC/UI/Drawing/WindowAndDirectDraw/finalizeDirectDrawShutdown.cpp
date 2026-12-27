#include "../WindowAndDirectDraw.func.hpp"

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00468070
        // FUNCTION: STRONGHOLDCRUSADER 0x00467E40
        void WindowAndDirectDraw::finalizeDirectDrawShutdown()
        {
            this->releaseSurfacesAndDirectDraw(TRUE);
            CoUninitialize();
        }

    }
}
}
