#include "../IdentityOptions.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"

#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00491ED0
        // FUNCTION: STRONGHOLDCRUSADER 0x00491D70
        void IdentityOptions::MenuItemRenderFunction_IdentityOptions_LordIcons(int button)
        {
            // 40 and 41 are the two image buttons beside the face; inside a game they are drawn inactive
            if (button >= 40) {
                if (DAT_GameCore.getAreWeInAInGameMenu()) {
                    OpenSHC::UI::MenuItems::ButtonRenderers::
                        RenderCurrentNotActiveButtonWithPossibleAlphaTexOnCurrentSurfaceUnk();
                    return;
                }
                OpenSHC::UI::MenuItems::ButtonRenderers::
                    MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
                return;
            }
            DAT_TextureRenderCoreObject.renderGM(
                OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 555, DAT_ButtonX, DAT_ButtonY);
            if (button == 23) {
                // the lord's own face in its frame
                DAT_TextureRenderCoreObject.drawBitmapFace(DAT_GameCore.lordIcon - 2, DAT_ButtonX + 4, DAT_ButtonY + 4);
                DAT_TextureRenderCoreObject.renderGM(
                    OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 541, DAT_ButtonX, DAT_ButtonY);
                return;
            }
            int imageID = 539;
            if (button == 22) {
                imageID = 540;
            }
            DAT_TextureRenderCoreObject.renderGM(
                OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, imageID, DAT_ButtonX, DAT_ButtonY);
            // buttons 21 and 22 are the two lord types: the selected one is framed
            if ((button == 21 && DAT_GameCore.selectedLordType == 0)
                || (button == 22 && DAT_GameCore.selectedLordType == 1)) {
                DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 514,
                    DAT_ButtonX - 6, DAT_ButtonY - 6, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 513, 0);
            }
        }

    }
}
}
