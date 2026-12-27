#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/AI/Tribes/AITribeIndex.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CCE30
    // FUNCTION: STRONGHOLDCRUSADER 0x004CCBE0
    int AICState::getRaidTribeForUnit(int playerID, int unitID)
    {
        int index = 0;
        for (; index < countof(DAT_SkirmishDefinedData.raidTribesUnitTypes); index++) {
            if (DAT_UnitsState.units[unitID].unitType == DAT_SkirmishDefinedData.raidTribesUnitTypes[index]
                || DAT_UnitsState.units[unitID].unitTypeToChangeInto
                    == DAT_SkirmishDefinedData.raidTribesUnitTypes[index])
                break;
        }

        int tribeIndex;
        if (index < 1)
            tribeIndex = OpenSHC::AI::Tribes::AITI_RAID_KNIGHTS;
        else if (index < 2)
            tribeIndex = OpenSHC::AI::Tribes::AITI_RAID_HORSE_ARCHERS;
        else if (index < 7)
            tribeIndex = OpenSHC::AI::Tribes::AITI_RAID_WALKING_RANGED;
        else if (index < 12)
            tribeIndex = OpenSHC::AI::Tribes::AITI_RAID_ASSASSIN_MACE_MONK_SLAVE_SPEAR;
        else if (index < 15)
            tribeIndex = OpenSHC::AI::Tribes::AITI_RAID_ARAB_SWORDSMAN_SWORDSMAN_PIKEMAN;
        else if (index < 20)
            tribeIndex = OpenSHC::AI::Tribes::AITI_RAID_SIEGE;
        else
            return 0;

        int tribeID = DAT_GameState.playerDataArray[playerID].aiTribeIDs[tribeIndex];
        if (tribeID != 0
            && DAT_TribesState.tribes[tribeID].uid == DAT_GameState.playerDataArray[playerID].aiTribeUIDs[tribeIndex])
            return tribeID;

        tribeID = DAT_TribesState.createTribeForPlayer(playerID);
        DAT_GameState.playerDataArray[playerID].aiTribeIDs[tribeIndex] = tribeID;
        DAT_GameState.playerDataArray[playerID].aiTribeUIDs[tribeIndex] = DAT_TribesState.tribes[tribeID].uid;
        return tribeID;
    }
}
}
