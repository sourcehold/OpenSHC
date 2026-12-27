#include "../NewMapMaptype.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/Audio/SFX/SoundEffectID.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/GmDataIndex.hpp"
#include "OpenSHC/Text/GameLanguage.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042F1A0
        // FUNCTION: STRONGHOLDCRUSADER 0x0042F140
        void NewMapMaptype::MenuItemRenderFunction_NewMapMaptype_Buttons(int buttonID)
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
            int textY = 19;
            int fontSize = 17;
            if (DAT_TextManagerObject.gameLanguage >= OpenSHC::Text::GL_FRENCH
                && DAT_TextManagerObject.gameLanguage <= OpenSHC::Text::GL_SPANISH) {
                fontSize = 18;
                textY = 20;
            }
            if (buttonID == 1) {
                // "New Castle Builder Map"
                DAT_TextManagerObject.renderTextFromTextGroupWithShadowNoBlend(OpenSHC::DE::SHCDE::TEXT_MAP_TITLES, 1,
                    DAT_ButtonX + 26, DAT_ButtonY + textY, OpenSHC::Text::TTA_LEFT,
                    OpenSHC::Rendering::Colors::COL_C2F0EB, 0, fontSize, FALSE);
            } else if (buttonID == 2) {
                // "New Custom Scenario Map"
                DAT_TextManagerObject.renderTextFromTextGroupWithShadowNoBlend(OpenSHC::DE::SHCDE::TEXT_SHC_STANDALONE,
                    2, DAT_ButtonX + 26, DAT_ButtonY + textY, OpenSHC::Text::TTA_LEFT,
                    OpenSHC::Rendering::Colors::COL_C2F0EB, 0, fontSize, FALSE);
            } else if (buttonID == 3) {
                // "New Crusader Map"
                DAT_TextManagerObject.renderTextFromTextGroupWithShadowNoBlend(OpenSHC::DE::SHCDE::TEXT_MAP_TITLES, 2,
                    DAT_ButtonX + 26, DAT_ButtonY + textY, OpenSHC::Text::TTA_LEFT,
                    OpenSHC::Rendering::Colors::COL_C2F0EB, 0, fontSize, FALSE);
            }
        }

    }
}
}
