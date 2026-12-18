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

        // FUNCTION: STRONGHOLDCRUSADER 0x004B65F0
        void InGameMenuIcons::MenuItemRenderFunction_InGameMenu_BikMessagePlayerShield(int unused, ...)
        {
            if (DAT_VideoBikQueue::instance.mbr_0x928) {
                dword shieldIndex = DAT_VideoBikQueue::instance.mbr_0x928;
                if ((int)DAT_VideoBikQueue::instance.mbr_0x928 < 0) {
                    shieldIndex = -DAT_VideoBikQueue::instance.mbr_0x928;
                }
                DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                    DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, shieldIndex + 469,
                    DAT_ButtonX::instance, DAT_ButtonY::instance);
                DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            }
        }

    }
}
}
