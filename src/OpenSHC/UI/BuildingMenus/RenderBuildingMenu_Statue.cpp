#include "../BuildingMenus.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/BGR24.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {

    using OpenSHC::DE::SHCDE::eTextSections;
    using OpenSHC::Rendering::Colors::BGR24;
    using OpenSHC::Text::TextAlignment;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // The argument temporaries mirror the original's evaluation order: written inline in the calls,
    // the positions are loaded after the text lookup and the match drops (measured).
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0043DEA0
    // FUNCTION: STRONGHOLDCRUSADER 0x0043DC60
    void BuildingMenus::RenderBuildingMenu_Statue()
    {
        int buildingID = DAT_BuildingsState.menuSelectedBuildingID;
        int blendStrength = 0;
        BOOLEnum keepOffsetX = FALSE;
        int fontSize = 17;
        BGR24 color = 0;
        TextAlignment alignment = OpenSHC::Text::TTA_LEFT;
        int y = DAT_MenuHandlerState.y + 467;
        int x = DAT_MenuHandlerState.x + 25;
        // "Statue"
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_IN_STATUE, 0), x, y, alignment,
            color, fontSize, keepOffsetX, blendStrength);
        if (DAT_BuildingsState.buildings[buildingID].owner == 0) {
            blendStrength = 0;
            keepOffsetX = FALSE;
            fontSize = 18;
            color = 0;
            alignment = OpenSHC::Text::TTA_LEFT;
            y = DAT_MenuHandlerState.y + 507;
            x = DAT_MenuHandlerState.x + 175;
            // "Here lies the poor bones of"
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MISC2, 1), x, y, alignment,
                color, fontSize, keepOffsetX, blendStrength);
            DAT_TextManagerObject.renderTextToScreen(
                DAT_GameSynchronyState.finalResults
                    .names[DAT_BuildingsState.buildings[buildingID].statueCommemoratingPlayerID],
                DAT_MenuHandlerState.x + 175, DAT_MenuHandlerState.y + 532, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE, 0);
        }
    }

}
}
