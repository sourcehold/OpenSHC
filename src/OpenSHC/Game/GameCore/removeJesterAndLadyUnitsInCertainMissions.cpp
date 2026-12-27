#include "../GameCore.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046BDF0
    // FUNCTION: STRONGHOLDCRUSADER 0x0046BBD0
    void GameCore::removeJesterAndLadyUnitsInCertainMissions()
    {
        if (this->missionNumber1to20 < 7) {
            DAT_GameState.mapAndTime.isJesterEnabled = 0;
            int const jesterID = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].jesterID;
            if (jesterID != 0
                && DAT_UnitsState.units[jesterID].uid
                    == DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].jesterUID) {
                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].jesterID = 0;
                DAT_UnitsState.units[jesterID].logicalState = Map::Units::ULS_REMOVE;
                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].jesterUID = 0;
            }
        } else {
            DAT_GameState.mapAndTime.isJesterEnabled = 1;
        }

        if (this->missionNumber1to20 < 11) {
            DAT_GameState.mapAndTime.isLadyEnabled = 0;
            int const ladyID = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].ladyID;
            if (ladyID != 0
                && DAT_UnitsState.units[ladyID].uid
                    == DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].ladyUID) {
                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].ladyID = 0;
                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].ladyUID = 0;
                DAT_UnitsState.units[ladyID].logicalState = Map::Units::ULS_REMOVE;
            }
        } else {
            DAT_GameState.mapAndTime.isLadyEnabled = 1;
        }
    }

}
}
