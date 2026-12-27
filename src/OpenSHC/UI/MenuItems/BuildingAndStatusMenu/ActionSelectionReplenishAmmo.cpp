#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

// fixme: bug in the original: only the path that spends the remaining stone returns a value; the only caller ignores
// the result
#pragma warning(disable : 4715)

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004661A0
        // FUNCTION: STRONGHOLDCRUSADER 0x00465F90
        short* BuildingAndStatusMenu::ActionSelectionReplenishAmmo(int playerID, int tribeID)
        {
            // the index is advanced right after the lookup, as in the original
            int i = 0;
            while (i < DAT_TribesState.tribes[tribeID].size) {
                int unitID = DAT_TribesState.getUnitIDForIndexInTribe(tribeID, i);
                i++;
                if (DAT_UnitsState.units[unitID].logicalState == OpenSHC::Map::Units::ULS_NORMAL
                    && DAT_UnitsState.units[unitID].dying == 0
                    && (DAT_UnitsState.units[unitID].unitType == OpenSHC::Map::Units::UT_S_CATAPULT
                        || DAT_UnitsState.units[unitID].unitType == OpenSHC::Map::Units::UT_S_TREBUCHET)) {
                    int missingAmmo = 20 - DAT_UnitsState.units[unitID].stoneAmmunition;
                    if (missingAmmo > 0) {
                        int stoneNeeded = (missingAmmo + 1) / 2;
                        // the stone stock is read again at every use: a local for it changes the register allocation
                        if (DAT_GameState.playerDataArray[playerID].currentResources[OpenSHC::Game::Resources::RT_STONE]
                            < stoneNeeded) {
                            if (DAT_GameState.playerDataArray[playerID]
                                    .currentResources[OpenSHC::Game::Resources::RT_STONE]
                                > 0) {
                                int ammo = DAT_GameState.playerDataArray[playerID]
                                               .currentResources[OpenSHC::Game::Resources::RT_STONE]
                                    * 2;
                                DAT_BuildingsState.processResourceLoss(playerID, OpenSHC::Game::Resources::RT_STONE,
                                    DAT_GameState.playerDataArray[playerID]
                                        .currentResources[OpenSHC::Game::Resources::RT_STONE],
                                    0);
                                DAT_UnitsState.units[unitID].stoneAmmunition += ammo;
                                return &DAT_UnitsState.units[unitID].stoneAmmunition;
                            }
                            break;
                        }
                        DAT_BuildingsState.processResourceLoss(
                            playerID, OpenSHC::Game::Resources::RT_STONE, stoneNeeded, 0);
                        DAT_UnitsState.units[unitID].stoneAmmunition += missingAmmo;
                    }
                }
            }
        }

    }
}
}
