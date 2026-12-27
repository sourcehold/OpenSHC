#include "../BuildingAndStatusPanel.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0043AB20
        // FUNCTION: STRONGHOLDCRUSADER 0x0043A8E0
        void BuildingAndStatusPanel::MenuItemRenderFunction_BuildingAndStatusMenu_AvailablePeasantsTextUpperRight(
            int param_1)
        {
            // x in a local first: without it the two loads swap registers.
            int const x = DAT_ButtonX - 5;
            // "Available Peasants"
            DAT_TextManagerObject.renderInGameTextWithShadow(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_IN_BARRACKS, 3), x, DAT_ButtonY,
                Text::TTA_RIGHT, Rendering::Colors::COL_B8EEFB, 0, 18, FALSE, 0);
            DAT_TextManagerObject.renderNumberWithShadow(
                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                        .availablePeasantsOrHousedPeasants
                    - DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                        .unrecruitablePeasantCount,
                DAT_ButtonX, DAT_ButtonY, Text::TTA_LEFT, Rendering::Colors::COL_B8EEFB, 0, 18, FALSE, 0);
        }

    }
}
}
