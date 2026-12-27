#include "../Campaign.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/Rendering/ScreenResolutionEnum.hpp"

#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DA6F0
        // FUNCTION: STRONGHOLDCRUSADER 0x004DA360
        void Campaign::ColorEntireScreen(ushort color)
        {
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1600x1200) {
                DAT_PencilRenderCore.drawColorBox(0, 0, 1599, 1199, color);
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1280x720) {
                DAT_PencilRenderCore.drawColorBox(0, 0, 1279, 719, color);
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1440x900) {
                DAT_PencilRenderCore.drawColorBox(0, 0, 1439, 899, color);
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1920x1080) {
                DAT_PencilRenderCore.drawColorBox(0, 0, 1919, 1079, color);
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1920x1200) {
                DAT_PencilRenderCore.drawColorBox(0, 0, 1919, 1199, color);
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1280x1024) {
                DAT_PencilRenderCore.drawColorBox(0, 0, 1279, 1023, color);
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1024x768) {
                DAT_PencilRenderCore.drawColorBox(0, 0, 1023, 767, color);
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_800x600) {
                DAT_PencilRenderCore.drawColorBox(0, 0, 799, 599, color);
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_2560x1600) {
                DAT_PencilRenderCore.drawColorBox(0, 0, 2559, 1599, color);
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_2560x1440) {
                DAT_PencilRenderCore.drawColorBox(0, 0, 2559, 1439, color);
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1366x768) {
                DAT_PencilRenderCore.drawColorBox(0, 0, 1365, 767, color);
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1680x1050) {
                DAT_PencilRenderCore.drawColorBox(0, 0, 1679, 1049, color);
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1600x900) {
                DAT_PencilRenderCore.drawColorBox(0, 0, 1599, 899, color);
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1360x768) {
                DAT_PencilRenderCore.drawColorBox(0, 0, 1359, 767, color);
            }
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1024x600) {
                DAT_PencilRenderCore.drawColorBox(0, 0, 1023, 599, color);
            }
        }

    }
}
}
