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

        // FUNCTION: STRONGHOLDCRUSADER 0x0042F140
        void NewMapMaptype::MenuItemRenderFunction_NewMapMaptype_Buttons(int buttonID, ...)
        {
            if (DAT_MenuTextInputState::instance.currentModalDialog != OpenSHC::UI::Enums::MMT_NO_MENU
                || DAT_MenuModalComposition1::instance.activeModalDialogID != OpenSHC::UI::Enums::MMT_NONE) {
                return;
            }
            if (buttonID == 7) {
                MACRO_CALL(OpenSHC::UI::MenuItems::ButtonRenderers_Func::
                        MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface)();
                return;
            }
            if (DAT_ButtonCurrentlyInteracting::instance) {
                if (DAT_TextureRenderCoreObject::instance.unknownSfxAndGmRelatedFlag) {
                    DAT_CurrentButtonGmDataIndex::instance = OpenSHC::Rendering::Enums::GDI_ICONS_FRONT_END_353_PIC_17;
                }
                MACRO_CALL(OpenSHC::UI::MenuItems::ButtonRenderers_Func::
                        MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface)();
                DAT_CurrentButtonPictureInGm::instance
                    = DAT_UIButtonDefinedData::instance.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex::instance]
                          .pictureInGm_0x4;
                if (INT_00b95abc::instance != buttonID) {
                    MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::setUpSFXToPlayUnk, DAT_SFXState::ptr)(
                        OpenSHC::Audio::SFX::SEID_UNKNOWN_0x92);
                }
                INT_00b95abc::instance = buttonID;
            } else {
                if (buttonID == INT_00b95abc::instance) {
                    INT_00b95abc::instance = -1;
                }
                if (DAT_TextureRenderCoreObject::instance.unknownSfxAndGmRelatedFlag) {
                    DAT_CurrentButtonGmDataIndex::instance = OpenSHC::Rendering::Enums::GDI_ICONS_FRONT_END_353_PIC_17;
                }
                MACRO_CALL(OpenSHC::UI::MenuItems::ButtonRenderers_Func::
                        MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface)();
            }
            int textY = 19;
            int fontSize = 17;
            if (DAT_TextManagerObject::instance.gameLanguage >= OpenSHC::Text::GL_FRENCH
                && DAT_TextManagerObject::instance.gameLanguage <= OpenSHC::Text::GL_SPANISH) {
                fontSize = 18;
                textY = 20;
            }
            if (buttonID == 1) {
                // "New Castle Builder Map"
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderText, DAT_TextManagerObject::ptr)(
                    OpenSHC::DE::SHCDE::TEXT_MAP_TITLES, 1, DAT_ButtonX::instance + 26, DAT_ButtonY::instance + textY,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 0, fontSize, FALSE);
            } else if (buttonID == 2) {
                // "New Custom Scenario Map"
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderText, DAT_TextManagerObject::ptr)(
                    OpenSHC::DE::SHCDE::TEXT_SHC_STANDALONE, 2, DAT_ButtonX::instance + 26,
                    DAT_ButtonY::instance + textY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 0,
                    fontSize, FALSE);
            } else if (buttonID == 3) {
                // "New Crusader Map"
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderText, DAT_TextManagerObject::ptr)(
                    OpenSHC::DE::SHCDE::TEXT_MAP_TITLES, 2, DAT_ButtonX::instance + 26, DAT_ButtonY::instance + textY,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 0, fontSize, FALSE);
            }
        }

    }
}
}
