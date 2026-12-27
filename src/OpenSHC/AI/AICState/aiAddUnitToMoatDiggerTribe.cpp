#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CCA90
    // FUNCTION: STRONGHOLDCRUSADER 0x004CC840
    void AICState::aiAddUnitToMoatDiggerTribe(int unitID)
    {
        int owner = DAT_UnitsState.units[unitID].owner;
        DAT_UnitsState.units[unitID].aiUnitBehaviourType = 5;
        int tribeID = DAT_GameState.playerDataArray[owner].aiTribeIDs[10];
        if (tribeID == 0
            || DAT_TribesState.tribes[tribeID].uid != DAT_GameState.playerDataArray[owner].aiTribeUIDs[10]) {
            tribeID = DAT_TribesState.createTribeForPlayer(owner);
            DAT_GameState.playerDataArray[owner].aiTribeIDs[10] = tribeID;
            DAT_GameState.playerDataArray[owner].aiTribeUIDs[10] = DAT_TribesState.tribes[tribeID].uid;
        }
        DAT_TribesState.addUnitToTribe(unitID, tribeID);
        DAT_TribesState.tribes[tribeID].unitStance = Map::Units::Behavior::USE_DEFENSIVE;
    }
}
}
