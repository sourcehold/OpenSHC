#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/AI/AIVUnitType.hpp"
#include "OpenSHC/AI/Tribes/AIVUnitTypeTribeArrayOffset.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D4890
    // FUNCTION: STRONGHOLDCRUSADER 0x004D44E0
    void AICState::sendOilMenForOilPickupOrToAIVLocations(int playerID)
    {
        int const oilSmelterID = DAT_GameState.playerDataArray[playerID]
                                     .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_OILSMELTER]
                                     .id;
        int count = DAT_GameState.playerDataArray[playerID].aivUnitLocationSlotLocationCount[1];
        if (count < 1) {
            return;
        }
        if (count == 10) {
            count = 9;
        }

        // Oil men tribes start at offset 71 in the tribe ID array
        for (int i = 1; i <= count; i++) {
            int const tribeID
                = DAT_GameState.playerDataArray[playerID].aiTribeIDs[OpenSHC::AI::Tribes::OFFSET_OILMAN + i];
            if (tribeID == 0) {
                continue;
            }
            if (DAT_TribesState.tribes[tribeID].uid
                != DAT_GameState.playerDataArray[playerID].aiTribeUIDs[OpenSHC::AI::Tribes::OFFSET_OILMAN + i]) {
                continue;
            }

            if (DAT_UnitsState.units[DAT_TribesState.tribes[tribeID].selectionTargetUnitID].resourceToDeposit != 0) {
                DAT_TribesState.clearTribeUnitsMoveExclusionFlag(tribeID);
                this->sendTribeToAIVLocationSlot(tribeID, OpenSHC::AI::AIVUT_ENGINEER, i - 1);
                continue;
            }

            // Send for oil duty
            if (oilSmelterID != 0) {
                DAT_UnitsState.relayTribeInstruction(tribeID, OpenSHC::Map::Units::UIT_ASSIGN_ENGINEERS_TO_BUILDING,
                    oilSmelterID, DAT_BuildingsState.buildings[oilSmelterID].uid, 0);
            }
        }
    }

}
}
