#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/AlphaAndButtonSurface.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/AlphaAndButtonSurfaceObj.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace BuildingAndStatusMenu {

            using WindowsHelper::Enums::BOOLEnum;

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00466530
            // FUNCTION: STRONGHOLDCRUSADER 0x00466320
            void MenuItemRenderFunction_BuildingAndStatusMenu_RepairBuildingButton(int unused)
            {
                int const buildingID = DAT_BuildingsState.menuSelectedBuildingID;
                BOOLEnum notDamaged = FALSE;
                DAT_ButtonUnknownZero = FALSE;
                if (DAT_BuildingsState.buildings[buildingID].owner != DAT_GameSynchronyState.currentPlayerSlotID) {
                    DAT_ButtonUnknownZero = TRUE;
                }
                if (!DAT_BuildingsState.updateRepairCostAndReturnIfDamaged(buildingID)) {
                    notDamaged = TRUE;
                }
                // The button is live when there is damage to repair and no enemy is within 30 (15 in a multiplayer
                // game).
                int requiredDistance;
                if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY) {
                    requiredDistance = 15;
                } else {
                    requiredDistance = 30;
                }
                // The flag is tested twice (one if/else holding the texts: quick_diff 0.9481 -> 0.6994)
                BOOLEnum const disabled
                    = DAT_PathFindingState.isEnemyUnitWithinDistance(DAT_BuildingsState.buildings[buildingID].owner,
                          DAT_BuildingsState.buildings[buildingID].x, DAT_BuildingsState.buildings[buildingID].y,
                          requiredDistance)
                    || notDamaged;
                if (disabled) {
                    DAT_ButtonCurrentlyInteracting = FALSE;
                    AlphaAndButtonSurfaceObj.renderBasicButton(8, OpenSHC::Rendering::Enums::RT_SCREEN_MENU);
                } else {
                    AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_SCREEN_MENU);
                }
                // "Repair"; the position in each arm (once before them: quick_diff 0.9481 -> 0.6623)
                if (disabled) {
                    int const textX = DAT_ButtonW / 2 + DAT_ButtonX;
                    int const textY = DAT_ButtonY + 7;
                    DAT_TextManagerObject.renderTextToScreen(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_BUBBLE_HELP_TEXT, 257),
                        textX, textY, Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_7CAAAF, 18, FALSE, 0);
                } else if (!DAT_ButtonCurrentlyInteracting) {
                    int const textX = DAT_ButtonW / 2 + DAT_ButtonX;
                    int const textY = DAT_ButtonY + 7;
                    DAT_TextManagerObject.renderTextToScreen(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_BUBBLE_HELP_TEXT, 257),
                        textX, textY, Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                } else {
                    int const textX = DAT_ButtonW / 2 + DAT_ButtonX;
                    int const textY = DAT_ButtonY + 7;
                    DAT_TextManagerObject.renderTextToScreen(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_BUBBLE_HELP_TEXT, 257),
                        textX, textY, Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                }
            }

        }
    }
}
}
