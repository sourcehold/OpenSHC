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

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00447FF0
    // FUNCTION: STRONGHOLDCRUSADER 0x00447DC0
    void StatusMenus::RenderStatusMenu_Overview()
    {
        INT_00b96120 = 71;
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
        DAT_TextureRenderCoreObject.renderLoadedGfx(0, DAT_MenuHandlerState.x + 18, DAT_MenuHandlerState.y + 455);
        int const nameY = DAT_MenuHandlerState.y + 463;
        int const nameX = DAT_MenuHandlerState.x + 141;
        TCHAR* const name = DAT_UserTextHandlerState.getTextArrayPointer(0);
        DAT_TextManagerObject.renderTextToScreen(name, nameX, nameY, OpenSHC::Text::TTA_CENTER, 0, 19, FALSE, 0);
        // the description, "and" and the popularity text are centred as one line
        int width = DAT_TextManagerObject.computeTextWidth(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_PLAYER_DESC,
                (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].fearFactorLevel != 0
                        ? OpenSHC::UI::MenuItems::BuildingAndStatusPanel::GetFearFactorDescriptionTextIndex()
                        : OpenSHC::UI::MenuItems::BuildingAndStatusPanel::GetPlayerMottoTextIndex())),
            19);
        width += DAT_TextManagerObject.computeTextWidth(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_PLAYER_DESC, 40), 19);
        int const widthPopularity = OpenSHC::UI::MenuItems::BuildingAndStatusPanel::GetPopularityDescriptionTextIndex();
        width += 12
            + DAT_TextManagerObject.computeTextWidth(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                         OpenSHC::DE::SHCDE::TEXT_PLAYER_DESC, widthPopularity),
                19);
        int const x = DAT_MenuHandlerState.x - width / 2 + 141;
        if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].fearFactorLevel != 0) {
            int const descY = DAT_MenuHandlerState.y + 578;
            int const description = OpenSHC::UI::MenuItems::BuildingAndStatusPanel::GetFearFactorDescriptionTextIndex();
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_PLAYER_DESC, description),
                x, descY, OpenSHC::Text::TTA_LEFT, 0, 19, FALSE, 0);
        } else {
            int const descY = DAT_MenuHandlerState.y + 578;
            int const description = OpenSHC::UI::MenuItems::BuildingAndStatusPanel::GetPlayerMottoTextIndex();
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_PLAYER_DESC, description),
                x, descY, OpenSHC::Text::TTA_LEFT, 0, 19, FALSE, 0);
        }
        // "and"
        int const andY = DAT_MenuHandlerState.y + 578;
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_PLAYER_DESC, 40), x + 6, andY,
            OpenSHC::Text::TTA_LEFT, 0, 19, TRUE, 0);
        int const popY = DAT_MenuHandlerState.y + 578;
        int const popularity = OpenSHC::UI::MenuItems::BuildingAndStatusPanel::GetPopularityDescriptionTextIndex();
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_PLAYER_DESC, popularity),
            x + 12, popY, OpenSHC::Text::TTA_LEFT, 0, 19, TRUE, 0);
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
    }
}
}
