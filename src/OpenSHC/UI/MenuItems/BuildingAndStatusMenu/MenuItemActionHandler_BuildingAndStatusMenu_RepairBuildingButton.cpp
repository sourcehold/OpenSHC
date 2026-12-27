#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Audio/MissingResourceState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Audio/SFX/ResourceLackSFX.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MissingResourceState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace BuildingAndStatusMenu {

            using WindowsHelper::Enums::BOOLEnum;

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00466370
            // FUNCTION: STRONGHOLDCRUSADER 0x00466160
            void MenuItemActionHandler_BuildingAndStatusMenu_RepairBuildingButton()
            {
                BOOLEnum notDamaged = FALSE;
                if (!DAT_BuildingsState.updateRepairCostAndReturnIfDamaged(DAT_BuildingsState.menuSelectedBuildingID)) {
                    notDamaged = TRUE;
                }
                int const buildingID = DAT_BuildingsState.menuSelectedBuildingID;
                // No repairs with an enemy within 30 (15 in a multiplayer game). Set before the call: written inline in
                // the call it moves the registers.
                int requiredDistance;
                if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY) {
                    requiredDistance = 15;
                } else {
                    requiredDistance = 30;
                }
                BOOLEnum const enemyTooClose = DAT_PathFindingState.isEnemyUnitWithinDistance(
                    DAT_BuildingsState.buildings[buildingID].owner, DAT_BuildingsState.buildings[buildingID].x,
                    DAT_BuildingsState.buildings[buildingID].y, requiredDistance);
                if (enemyTooClose || notDamaged) {
                    return;
                }
                DAT_BuildingsState.updateRepairCostAndReturnIfDamaged(DAT_BuildingsState.menuSelectedBuildingID);
                // Cost against stock in this order, as the original compares them.
                if (DAT_BuildingsState.INT_SelectedBuildingStoneWoodCost
                    > DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                        .currentResources[Game::Resources::RT_WOOD]) {
                    DAT_MissingResourceState.playResourceLackSFX(1, Audio::SFX::RLSFX_WOOD);
                    return;
                }
                if (DAT_BuildingsState.INT_SelectedBuildingStoneRepairCost
                    > DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                        .currentResources[Game::Resources::RT_STONE]) {
                    DAT_MissingResourceState.playResourceLackSFX(1, Audio::SFX::RLSFX_STONE);
                    return;
                }
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_BuildingsState.INT_SelectedBuildingStoneRepairCost;
                DAT_GameSynchronyState.DAT_GameCommandParam0 = DAT_BuildingsState.menuSelectedBuildingID;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = DAT_BuildingsState.buildings[buildingID].uid;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = DAT_BuildingsState.INT_SelectedBuildingStoneWoodCost;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_REPAIR_TOWER);
            }

        }
    }
}
}
