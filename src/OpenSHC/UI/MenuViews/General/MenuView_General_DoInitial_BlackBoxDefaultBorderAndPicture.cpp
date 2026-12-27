#include "../General.func.hpp"

#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UnknownGFXIndex.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00426010
        // FUNCTION: STRONGHOLDCRUSADER 0x00425F60
        void General::MenuView_General_DoInitial_BlackBoxDefaultBorderAndPicture()
        {
            DAT_PencilRenderCore.drawColorBox(
                0, 0, DAT_WindowAndDirectDraw.resolutionX, DAT_WindowAndDirectDraw.resolutionY, COL_BLACK.shortValue);
            OpenSHC::UI::MenuViews::General::DrawOuterMenuBorder();
            DAT_TextureRenderCoreObject.drawGfxOnFlaggedSurface(DAT_UnknownGFXIndex,
                (DAT_WindowAndDirectDraw.resolutionX
                    - DAT_TextureRenderCoreObject.loadedGfxArray[DAT_UnknownGFXIndex].width)
                    / 2,
                (DAT_WindowAndDirectDraw.resolutionY
                    - DAT_TextureRenderCoreObject.loadedGfxArray[DAT_UnknownGFXIndex].height)
                    / 2);
            int const borderHeight = DAT_WindowAndDirectDraw.mainMenuBorderHeight;
            int const borderWidth = DAT_WindowAndDirectDraw.mainMenuBorderWidth;
            Menu* const menu = DAT_MenuHandlerState.currentMenu;
            menu->xPosition = borderWidth;
            menu->yPosition = borderHeight;
            DAT_MenuHandlerState.x = borderWidth;
            DAT_MenuHandlerState.y = borderHeight;
        }

    }
}
}
