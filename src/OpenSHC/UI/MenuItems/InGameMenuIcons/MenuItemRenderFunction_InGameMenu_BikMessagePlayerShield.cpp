#include "../InGameMenuIcons.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"

#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B6760
        // FUNCTION: STRONGHOLDCRUSADER 0x004B65F0
        void InGameMenuIcons::MenuItemRenderFunction_InGameMenu_BikMessagePlayerShield(int unused)
        {
            if (DAT_VideoBikQueue.shieldPlayerID_0x928) {
                dword shieldIndex = DAT_VideoBikQueue.shieldPlayerID_0x928;
                if ((int)DAT_VideoBikQueue.shieldPlayerID_0x928 < 0) {
                    shieldIndex = -DAT_VideoBikQueue.shieldPlayerID_0x928;
                }
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_TextureRenderCoreObject.renderGM(
                    OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, shieldIndex + 469, DAT_ButtonX, DAT_ButtonY);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            }
        }

    }
}
}
