#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00466300
        // FUNCTION: STRONGHOLDCRUSADER 0x004660F0
        void BuildingAndStatusMenu::ActionSetBuildingSleepState(int playerID, int buildingType)
        {
            if (buildingType >= Map::Buildings::BT_CESSPIT) {
                return;
            }
            if (DAT_GameState.playerDataArray[playerID].snoozedBuildings[buildingType]) {
                DAT_GameState.playerDataArray[playerID].snoozedBuildings[buildingType] = false;
                if (playerID == DAT_GameSynchronyState.currentPlayerSlotID) {
                    DAT_SFXState.playWAVSFX(S_OTHER_WARNING7_WAV_005A58B0);
                }
            } else {
                DAT_GameState.playerDataArray[playerID].snoozedBuildings[buildingType] = true;
                if (playerID == DAT_GameSynchronyState.currentPlayerSlotID) {
                    DAT_SFXState.playWAVSFX(SFX_WORKHALTEDMYLORD);
                }
            }
            DAT_BuildingsState.updateAllBuildingsSnoozedState(playerID, buildingType);
        }

    }
}
}
