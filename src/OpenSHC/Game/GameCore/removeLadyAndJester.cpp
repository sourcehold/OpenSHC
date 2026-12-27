#include "../GameCore.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046BEB0
    // FUNCTION: STRONGHOLDCRUSADER 0x0046BC90
    void GameCore::removeLadyAndJester()
    {
        DAT_GameState.mapAndTime.isJesterEnabled = 0;
        DAT_GameState.mapAndTime.isLadyEnabled = 0;

        int const ladyID = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].ladyID;
        if (ladyID != 0
            && DAT_UnitsState.units[ladyID].uid
                == DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].ladyUID) {
            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].ladyID = 0;
            DAT_UnitsState.units[ladyID].logicalState = Map::Units::ULS_REMOVE;
            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].ladyUID = 0;
        }

        int const jesterID = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].jesterID;
        if (jesterID != 0
            && DAT_UnitsState.units[jesterID].uid
                == DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].jesterUID) {
            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].jesterID = 0;
            DAT_UnitsState.units[jesterID].logicalState = Map::Units::ULS_REMOVE;
            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].jesterUID = 0;
        }
    }

}
}
