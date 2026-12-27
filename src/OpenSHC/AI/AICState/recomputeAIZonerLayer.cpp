#include "../AICState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CE3F0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CE1A0
    void AICState::recomputeAIZonerLayer()
    {
        DAT_TroopValueState.attackInfo.playerInfo[0].currentPlayerID_OR_attackedPlayerID_OR_one = 1;
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(DAT_TileMapState.AIZoneLayer), 0, DAT_TileMapState.AIZoneLayer);
        DAT_PathFindingState.computeAIZoneLayer(1, 2, 1);
        DAT_PathFindingState.updateWalkLayerAndAIPathCostLayer(252, 0, 1, 1);
        DAT_GameState.playerDataArray[1].aiZonePathDistance = DAT_PathFindingState.distance;
        DAT_TroopValueState.attackInfo.playerInfo[0].currentPlayerID_OR_attackedPlayerID_OR_one = 1;
    }

}
}
