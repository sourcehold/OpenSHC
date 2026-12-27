#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/string-literals.hpp"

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
                    DAT_SFXState.playWAVSFX(s_other_warning7_wav_005a58b0);
                }
            } else {
                DAT_GameState.playerDataArray[playerID].snoozedBuildings[buildingType] = true;
                if (playerID == DAT_GameSynchronyState.currentPlayerSlotID) {
                    DAT_SFXState.playWAVSFX(SFX_WorkHaltedMyLord);
                }
            }
            DAT_BuildingsState.updateAllBuildingsSnoozedState(playerID, buildingType);
        }

    }
}
}
