#include "../AICState.func.hpp"

#include "OpenSHC/AI/AIVUnitType.hpp"
#include "OpenSHC/AI/AIVUnitTypeInt.hpp"
#include "OpenSHC/AI/Tribes/AIVUnitTypeMaxLocationPair.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::AI::AIVUnitType;
    using OpenSHC::AI::AIVUnitTypeInt;
    using OpenSHC::AI::Tribes::AIVUnitTypeMaxLocationPair;
    using OpenSHC::Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D44E0
    // FUNCTION: STRONGHOLDCRUSADER 0x004D4130
    void AICState::sendRangedUnitTribesToAIVSlotsOrKeepIfNervous(int playerID)
    {
        for (int i = 0; i < 5; i++) {
            int const count = DAT_GameState.playerDataArray[playerID].aivUnitLocationSlotLocationCount
                                  [DAT_SkirmishDefinedData.MaxAIVLocationForRangedUnits[i].aivUnitType];
            for (int j = 0; j < count; j++) {
                int const tribeID
                    = DAT_GameState.playerDataArray[playerID]
                          .aiTribeIDs[DAT_SkirmishDefinedData.MaxAIVLocationForRangedUnits[i].tribeArrayOffset + j];
                if (tribeID == 0) {
                    continue;
                }
                if (DAT_TribesState.tribes[tribeID].uid
                    != DAT_GameState.playerDataArray[playerID]
                        .aiTribeUIDs[DAT_SkirmishDefinedData.MaxAIVLocationForRangedUnits[i].tribeArrayOffset + j]) {
                    continue;
                }

                if (DAT_GameState.playerDataArray[playerID].aiNervousActionsTracker > 0) {
                    if ((DAT_TileMapState.LogicLayer
                                [DAT_UnitsState.units[DAT_TribesState.tribes[tribeID].selectionTargetUnitID].tile]
                            & (L_KEEP_NON_MANOR_HOUSE | L_WALL_OR_GATEHOUSE))
                        == 0) {
                        this->sendUnitsToKeep(tribeID, playerID);
                    }
                } else {
                    this->sendTribeToAIVLocationSlot(
                        tribeID, (AIVUnitType)DAT_SkirmishDefinedData.MaxAIVLocationForRangedUnits[i].aivUnitType, j);
                }
            }
        }
    }

}
}
