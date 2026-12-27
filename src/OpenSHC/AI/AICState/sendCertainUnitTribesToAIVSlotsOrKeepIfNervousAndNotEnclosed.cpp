#include "../AICState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/AI/AIVUnitType.hpp"
#include "OpenSHC/AI/AIVUnitTypeInt.hpp"
#include "OpenSHC/AI/Tribes/AIVUnitTypeMaxLocationPair.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::AI::AIVUnitType;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D45D0
    // FUNCTION: STRONGHOLDCRUSADER 0x004D4220
    void AICState::sendCertainUnitTribesToAIVSlotsOrKeepIfNervousAndNotEnclosed(int playerID)
    {
        BOOLEnum const enclosed = DAT_GameState.checkKeepEnclosed(playerID);

        for (int i = 0; i < countof(DAT_SkirmishDefinedData.MaxAIVLocationForGroundUnits); i++) {
            int const count = DAT_GameState.playerDataArray[playerID].aivUnitLocationSlotLocationCount
                                  [DAT_SkirmishDefinedData.MaxAIVLocationForGroundUnits[i].aivUnitType];
            for (int j = 0; j < count; j++) {
                int const tribeID
                    = DAT_GameState.playerDataArray[playerID]
                          .aiTribeIDs[DAT_SkirmishDefinedData.MaxAIVLocationForGroundUnits[i].tribeArrayOffset + j];
                if (tribeID != 0
                    && DAT_TribesState.tribes[tribeID].uid
                        == DAT_GameState.playerDataArray[playerID]
                            .aiTribeUIDs[DAT_SkirmishDefinedData.MaxAIVLocationForGroundUnits[i].tribeArrayOffset
                                + j]) {
                    if (DAT_GameState.playerDataArray[playerID].aiNervousActionsTracker <= 0 || enclosed) {
                        this->sendTribeToAIVLocationSlot(tribeID,
                            (AIVUnitType)DAT_SkirmishDefinedData.MaxAIVLocationForGroundUnits[i].aivUnitType, j);
                    } else {
                        this->sendUnitsToKeep(tribeID, playerID);
                    }
                }

                // NOTE: the original sets the stance even when the tribe is invalid (tribeID may be 0)
                if (DAT_GameState.playerDataArray[playerID].aiNervousActionsTracker <= 0 || enclosed) {
                    DAT_TribesState.tribes[tribeID].unitStance = OpenSHC::Map::Units::Behavior::USE_AGGRESSIVE;
                } else {
                    DAT_TribesState.tribes[tribeID].unitStance = OpenSHC::Map::Units::Behavior::USE_DEFENSIVE;
                }
            }
        }
    }

}
}
