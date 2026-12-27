#include "../BuildMenu.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/UI/MenuItems/InGameMenu.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_StopHandlingMenuItems.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace BuildMenu {

            using Map::Units::UnitType;

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00446B50
            // FUNCTION: STRONGHOLDCRUSADER 0x00446920
            void MenuItemActionHandler_BuildMenu_UnitActionButtons(int button)
            {
                if (DAT_GameSynchronyState.syncStatus != 0) {
                    return;
                }
                if (DAT_GameSynchronyState.isSaveInProgress != 0) {
                    return;
                }
                // The player in a local: it keeps the player's data offset in a register for button 22.
                int const player = DAT_GameSynchronyState.currentPlayerSlotID;
                if (DAT_GameState.playerDataArray[player].lordKilledByPlayerID != 0) {
                    return;
                }
                if (DAT_GameState.playerDataArray[player].gameEndState != 0) {
                    if (DAT_GameSynchronyState.currentGameMode == Game::GM_SOLITARY) {
                        return;
                    }
                    if (DAT_GameState.mapAndTime.gameOver != player) {
                        return;
                    }
                }
                OpenSHC::UI::MenuItems::InGameMenu::SetTribesPatrolButtonPressed(FALSE);
                // Most buttons set a unit control mode and the cursor image for it; 3 and 8 also queue a command for
                // the selected units, 30 and 31 only queue one.
                switch (button) {
                case 1:
                    DAT_UnitsState.pendingUnitControlMode = 1;
                    DAT_UnitsState.unitControlMode = 1;
                    DAT_TileMapState.cursorOverlayImageBase = 0;
                    DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                    return;
                case 3:
                    DAT_UnitsState.unitControlMode = 1;
                    DAT_UnitsState.pendingUnitControlMode = 1;
                    DAT_UnitsState.queueDisbandAndAttackCommand2Params(DAT_TribesState.DAT_CurrentTribeID, 3);
                    DAT_TileMapState.cursorOverlayImageBase = 0;
                    DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                    return;
                case 4:
                    DAT_TileMapState.attackTargetUnitID = 0;
                    DAT_UnitsState.pendingUnitControlMode = 4;
                    DAT_UnitsState.unitControlMode = 4;
                    DAT_TileMapState.cursorOverlayImageBase = 32;
                    DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                    return;
                case 20:
                    // Only with an engineer selected.
                    if (DAT_UnitsState.returnFirstSelectedEngineer()) {
                        DAT_TileMapState.attackTargetUnitID = 0;
                        DAT_UnitsState.pendingUnitControlMode = 20;
                        DAT_UnitsState.unitControlMode = 20;
                        DAT_TileMapState.cursorOverlayImageBase = 32;
                        DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                        return;
                    }
                    DAT_StopHandlingMenuItems = 0;
                    return;
                case 5: {
                    // An engineer carrying a resource takes mode 20, as button 20 does; tunnelers dig a tunnel.
                    if (DAT_UnitsState.getSelectedEngineerCarryingResource()) {
                        DAT_TileMapState.attackTargetUnitID = 0;
                        DAT_UnitsState.pendingUnitControlMode = 20;
                        DAT_UnitsState.unitControlMode = 20;
                        DAT_TileMapState.cursorOverlayImageBase = 32;
                        DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                        return;
                    }
                    if (DAT_UnitsState.selectionContainsTunnelersOnly()) {
                        General::MenuItemActionHandler_General_ToolbarButtonPressed(Map::M_MAPPER_TUNNEL_CONSTRUCTION);
                        return;
                    }
                    UnitType const unitType = DAT_UnitsState.getUnitTypeOfFirstSelectedUnit();
                    int const engineID = DAT_UnitsState.getFirstSelectedCatapultOrTrebuchetID();
                    if ((unitType == Map::Units::UT_S_CATAPULT || unitType == Map::Units::UT_S_TREBUCHET)
                        && DAT_UnitsState.units[engineID]
                                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                            == 0) {
                        return;
                    }
                    DAT_UnitsState.pendingUnitControlMode = 5;
                    DAT_UnitsState.unitControlMode = 5;
                    DAT_TileMapState.field_0x554a08 = 15;
                    DAT_TileMapState.cursorOverlayImageBase = 32;
                    DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                    return;
                }
                case 22: {
                    // Throw a cow: needs a cow and a manned catapult or trebuchet.
                    if (DAT_GameState.playerDataArray[player].availableCows <= 0) {
                        return;
                    }
                    UnitType const unitType = DAT_UnitsState.getUnitTypeOfFirstSelectedUnit();
                    int const engineID = DAT_UnitsState.getFirstSelectedCatapultOrTrebuchetID();
                    if ((unitType != Map::Units::UT_S_CATAPULT && unitType != Map::Units::UT_S_TREBUCHET)
                        || DAT_UnitsState.units[engineID]
                                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                            == 0) {
                        return;
                    }
                    DAT_UnitsState.pendingUnitControlMode = 22;
                    DAT_UnitsState.unitControlMode = 22;
                    DAT_TileMapState.field_0x554a08 = 15;
                    DAT_TileMapState.cursorOverlayImageBase = 32;
                    DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                    return;
                }
                case 8:
                    DAT_UnitsState.pendingUnitControlMode = 8;
                    DAT_UnitsState.unitControlMode = 8;
                    DAT_UnitsState.queueDisbandAndAttackCommand2Params(DAT_TribesState.DAT_CurrentTribeID, 8);
                    DAT_TileMapState.cursorOverlayImageBase = 0;
                    DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                    return;
                case 30:
                    // Patrol, only when the first selected unit is the player's (UT_INVALID means another player's).
                    if (DAT_UnitsState.getUnitTypeOfFirstSelectedUnit() != Map::Units::UT_INVALID) {
                        DAT_UnitsState.queueDisbandAndAttackCommand2Params(DAT_TribesState.DAT_CurrentTribeID, 30);
                        DAT_TribesState.playPatrolCommandSpeech(DAT_TribesState.DAT_CurrentTribeID);
                        return;
                    }
                    DAT_StopHandlingMenuItems = 0;
                    return;
                case 31:
                    DAT_UnitsState.queueDisbandAndAttackCommand2Params(DAT_TribesState.DAT_CurrentTribeID, 31);
                    return;
                }
            }

        }
    }
}
}
