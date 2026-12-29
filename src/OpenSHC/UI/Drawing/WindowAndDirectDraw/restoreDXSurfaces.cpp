#include "../WindowAndDirectDraw.func.hpp"

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00468200
        // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00468200
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004680F0
        // FUNCTION: STRONGHOLDCRUSADER 0x00467EC0
        BOOLEnum WindowAndDirectDraw::restoreDXSurfaces()
        {
            if (this->NOTSelfBufferOrWindowMode_0xf8 == TRUE) {
                if (this->directDrawPrimarySurfacePointer == NULL
                    || this->directDrawPrimarySurfacePointer->Restore() != DD_OK) {
                    return FALSE;
                }
            }
            if (this->directDrawBackbufferSurfacePointer == NULL
                || this->directDrawBackbufferSurfacePointer->Restore() != DD_OK) {
                return FALSE;
            }
            if (this->directDrawOffscreenSurfacePointer_screenMenu == NULL
                || this->directDrawOffscreenSurfacePointer_screenMenu->Restore() != DD_OK) {
                return FALSE;
            }
            if (this->directDrawOffscreenSurfacePointer_mapGame == NULL
                || this->directDrawOffscreenSurfacePointer_mapGame->Restore() != DD_OK) {
                return FALSE;
            }
            return TRUE;
        }

    }
}
}
