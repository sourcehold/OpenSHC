#include "../GameStateStructures.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00455F70
    // FUNCTION: STRONGHOLDCRUSADER 0x00455D40
    void GameStateStructures::clearMapAndTimeAndPlayerData()
    {
        for (int playerID = 0; playerID < 9; ++playerID) {
            DAT_LowLevelMemory.fillMemory_ByteValue(
                sizeof(this->playerDataArray[playerID]), '\0', &this->playerDataArray[playerID]);
        }
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(DAT_GameState.mapAndTime), '\0', &DAT_GameState.mapAndTime);
    }

}
}
