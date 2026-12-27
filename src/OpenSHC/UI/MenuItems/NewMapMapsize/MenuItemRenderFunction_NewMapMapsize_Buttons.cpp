#include "../NewMapMapsize.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/Audio/SFX/SoundEffectID.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/GmDataIndex.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonGmDataIndex.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonPictureInGm.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UIButtonDefinedData.hpp"
#include "OpenSHC/Globals/INT_00b95abc.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042F8A0
        // FUNCTION: STRONGHOLDCRUSADER 0x0042F7F0
        void NewMapMapsize::MenuItemRenderFunction_NewMapMapsize_Buttons(int buttonID)
        {
            if (DAT_MenuTextInputState.currentModalDialog != OpenSHC::UI::Enums::MMT_NO_MENU
                || DAT_MenuModalComposition1.activeModalDialogID != OpenSHC::UI::Enums::MMT_NONE) {
                return;
            }
            if (buttonID == 7) {
                OpenSHC::UI::MenuItems::ButtonRenderers::
                    MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
                return;
            }
            if (DAT_ButtonCurrentlyInteracting) {
                if (DAT_TextureRenderCoreObject.unknownSfxAndGmRelatedFlag) {
                    DAT_CurrentButtonGmDataIndex = OpenSHC::Rendering::Enums::GDI_ICONS_FRONT_END_353_PIC_17;
                }
                OpenSHC::UI::MenuItems::ButtonRenderers::
                    MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
                DAT_CurrentButtonPictureInGm
                    = DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex].pictureInGm_0x4;
                if (INT_00b95abc != buttonID) {
                    DAT_SFXState.scheduleSFX(OpenSHC::Audio::SFX::SEID_SHIELD_ROLLOVER);
                }
                INT_00b95abc = buttonID;
            } else {
                if (buttonID == INT_00b95abc) {
                    INT_00b95abc = -1;
                }
                if (DAT_TextureRenderCoreObject.unknownSfxAndGmRelatedFlag) {
                    DAT_CurrentButtonGmDataIndex = OpenSHC::Rendering::Enums::GDI_ICONS_FRONT_END_353_PIC_17;
                }
                OpenSHC::UI::MenuItems::ButtonRenderers::
                    MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
            }
            int mapSize;
            switch (buttonID) {
            default:
                mapSize = OpenSHC::Map::MC_MAP_SIZE_400;
                break;
            case 3:
                mapSize = OpenSHC::Map::MC_MAP_SIZE_300;
                break;
            case 2:
                mapSize = OpenSHC::Map::MC_MAP_SIZE_200;
                break;
            case 1:
                mapSize = OpenSHC::Map::MC_MAP_SIZE_160;
                break;
            }
            char sizeText[20];
            // "%dx%d"
            OpenSHC::OS::_sprintf(sizeText, s__dx_d_005a22fc, mapSize, mapSize);
            DAT_TextManagerObject.renderInGameTextWithShadow(sizeText, DAT_ButtonX, DAT_ButtonY + 19,
                (OpenSHC::Text::TextAlignment)DAT_ButtonW, OpenSHC::Rendering::Colors::COL_C2F0EB, 0, 17, FALSE, 0);
        }

    }
}
}
