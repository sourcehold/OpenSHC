#include "../AICState.func.hpp"

#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CD3B0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CD160
    void AICState::digNearestMoat(int playerID)
    {
        int tribeID = DAT_GameState.playerDataArray[playerID].aiTribeIDs[10];
        if (tribeID == 0)
            return;
        if (DAT_TribesState.tribes[tribeID].uid != DAT_GameState.playerDataArray[playerID].aiTribeUIDs[10])
            return;
        if (DAT_TribesState.tribes[tribeID].size <= 0)
            return;
        if (DAT_TribesState.tribes[tribeID].percentageDiggingMoat > ATAP_DIGGING_MOAT_ABOVE)
            return;

        if (DAT_TileMapState.countUnfinishedMoatTilesForPlayer(playerID) <= 0) {
            this->sendUnitsToKeep(tribeID, playerID);
            return;
        }

        int targetUnitID = DAT_TribesState.tribes[tribeID].selectionTargetUnitID;
        int tile = DAT_TileMapState.findNearestFriendlyMoatTileForDigging(playerID, targetUnitID, 1);
        if (tile <= -1)
            return;

        DAT_TileMapState.setXYBasedOnMoatID(
            tile, 1, DAT_UnitsState.units[targetUnitID].x, DAT_UnitsState.units[targetUnitID].y);
        if (DAT_TribesState.updateTribeRallyFlags(tribeID) != 0)
            return;

        DAT_TribesState.giveTribeAnInstruction(
            tribeID, Map::Units::UIT_DIG_MOAT, DAT_TileMapState.ALG_MoatXResult, DAT_TileMapState.ALG_MoatYResult, 0);
        DAT_TribesState.tribes[tribeID].unitStance = Map::Units::Behavior::USE_STAND_GROUND;
    }
}
}
