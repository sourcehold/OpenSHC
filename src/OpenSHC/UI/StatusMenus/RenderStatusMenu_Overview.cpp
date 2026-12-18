#include "../StatusMenus.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/BuildingAndStatusPanel.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/BGR24.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"
#include "OpenSHC/Globals/INT_00b96120.hpp"

namespace OpenSHC {
namespace UI {

    using OpenSHC::DE::SHCDE::eTextSections;
    using OpenSHC::Rendering::Colors::BGR24;
    using OpenSHC::Rendering::Enums::RenderTarget;
    using OpenSHC::Text::TextAlignment;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADER 0x00447DC0
    void StatusMenus::RenderStatusMenu_Overview()
    {
        INT_00b96120::instance = 71;
        DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
        MACRO_CALL_MEMBER(
            OpenSHC::UI::Drawing::TextureRenderCore_Func::renderLoadedGfx, DAT_TextureRenderCoreObject::ptr)(
            0, DAT_MenuHandlerState::instance.x + 18, DAT_MenuHandlerState::instance.y + 455);
        int const nameY = DAT_MenuHandlerState::instance.y + 463;
        int const nameX = DAT_MenuHandlerState::instance.x + 141;
        char* const name = MACRO_CALL_MEMBER(
            OpenSHC::Text::UserTextHandler_Func::getTextArrayPointer, DAT_UserTextHandlerState::ptr)(0);
        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
            name, nameX, nameY, OpenSHC::Text::TTA_CENTER, 0, 19, FALSE, 0);
        // the description, "and" and the popularity text are centred as one line
        int width = MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::computeTextWidth, DAT_TextManagerObject::ptr)(
            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_PLAYER_DESC,
                (DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                .fearFactorLevel
                            != 0
                        ? MACRO_CALL(OpenSHC::UI::MenuItems::BuildingAndStatusPanel_Func::SomeFearFactorComputation)()
                        : MACRO_CALL(
                              OpenSHC::UI::MenuItems::BuildingAndStatusPanel_Func::SomeGoldRelatedComputation)())),
            19);
        width += MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::computeTextWidth, DAT_TextManagerObject::ptr)(
            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_PLAYER_DESC, 40),
            19);
        int const widthPopularity
            = MACRO_CALL(OpenSHC::UI::MenuItems::BuildingAndStatusPanel_Func::SomePopularityRelatedComputation)();
        width += 12
            + MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::computeTextWidth, DAT_TextManagerObject::ptr)(
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                    DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_PLAYER_DESC, widthPopularity),
                19);
        int const x = DAT_MenuHandlerState::instance.x - width / 2 + 141;
        if (DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                .fearFactorLevel
            != 0) {
            int const descY = DAT_MenuHandlerState::instance.y + 578;
            int const description
                = MACRO_CALL(OpenSHC::UI::MenuItems::BuildingAndStatusPanel_Func::SomeFearFactorComputation)();
            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                    DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_PLAYER_DESC, description),
                x, descY, OpenSHC::Text::TTA_LEFT, 0, 19, FALSE, 0);
        } else {
            int const descY = DAT_MenuHandlerState::instance.y + 578;
            int const description
                = MACRO_CALL(OpenSHC::UI::MenuItems::BuildingAndStatusPanel_Func::SomeGoldRelatedComputation)();
            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                    DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_PLAYER_DESC, description),
                x, descY, OpenSHC::Text::TTA_LEFT, 0, 19, FALSE, 0);
        }
        // "and"
        int const andY = DAT_MenuHandlerState::instance.y + 578;
        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_PLAYER_DESC, 40),
            x + 6, andY, OpenSHC::Text::TTA_LEFT, 0, 19, TRUE, 0);
        int const popY = DAT_MenuHandlerState::instance.y + 578;
        int const popularity
            = MACRO_CALL(OpenSHC::UI::MenuItems::BuildingAndStatusPanel_Func::SomePopularityRelatedComputation)();
        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_PLAYER_DESC, popularity),
            x + 12, popY, OpenSHC::Text::TTA_LEFT, 0, 19, TRUE, 0);
        DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
    }
}
}
