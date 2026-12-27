#include "../AICState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D3270
    // FUNCTION: STRONGHOLDCRUSADER 0x004D2EC0
    void AICState::computeAttackPossibilities(int playerID)
    {
        // the original forms the field address once before the first call and reloads it for every later use;
        // the first use reads the field directly, which keeps the multiply in its own register
        int const& attackedPlayerID = DAT_GameState.playerDataArray[playerID].attackedPlayerID;
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(DAT_TileMapState.AIInfoLayer), 0, DAT_TileMapState.AIInfoLayer);
        this->setAttackPrimeInfo(playerID, DAT_GameState.playerDataArray[playerID].attackedPlayerID);
        DAT_TroopValueState.recomputeTargetedBuildingTilesArray(playerID);
        DAT_TroopValueState.recomputeAttackInfo(playerID, attackedPlayerID);
        DAT_TroopValueState.computeSiegeSpotScores(attackedPlayerID, playerID);
        DAT_TroopValueState.countAvailableScaleValueSlots(TRUE, playerID);
        DAT_TroopValueState.countAvailableTownValueSlots(TRUE, playerID);
        DAT_TroopValueState.countAvailableGateValueSlots(TRUE, playerID);
        DAT_TroopValueState.countAvailableWideValueSlots(TRUE, playerID);
        DAT_TroopValueState.countAvailableMoatValueSlots(TRUE, playerID);
        DAT_GameState.calculateAttackVectorsToCampFireOfPlayer(attackedPlayerID);
    }

}
}
