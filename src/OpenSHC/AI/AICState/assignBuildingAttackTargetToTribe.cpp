#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/AI/Tribes/AITribeIndex.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CFB70
    // FUNCTION: STRONGHOLDCRUSADER 0x004CF920
    BOOLEnum AICState::assignBuildingAttackTargetToTribe(int tribeIndex, int tribeType)
    {
        int owner = DAT_TribesState.tribes[tribeIndex].owner;
        int targetBuildingID = DAT_TribesState.tribes[tribeIndex].targetBuildingID;
        if (tribeType == OpenSHC::AI::Tribes::AITI_BREACH_08_01
            || tribeType == OpenSHC::AI::Tribes::AITI_BREACH_BASIC_07_01
            || tribeType == OpenSHC::AI::Tribes::AITI_BREACH_BASIC_04_01
            || tribeType == OpenSHC::AI::Tribes::AITI_BREACH_BASIC_03_01)
            return FALSE;

        if (targetBuildingID != 0
            && DAT_BuildingsState.buildings[targetBuildingID].uid
                == DAT_TribesState.tribes[tribeIndex].targetBuildingUID
            && DAT_BuildingsState.buildings[targetBuildingID].fireDuration == 0)
            return TRUE;

        DAT_TribesState.tribes[tribeIndex].targetBuildingID = 0;
        int buildingID = this->chooseRandomBuildingIDFromPlayersArrayOfBuildings(
            DAT_GameState.playerDataArray[owner].attackedPlayerID);
        if (buildingID == 0)
            return FALSE;

        DAT_UnitsState.queueDisbandAndAttackCommand4Params(tribeIndex, OpenSHC::Map::Units::UIT_ATTACK_BUILDING,
            buildingID, DAT_BuildingsState.buildings[buildingID].uid);
        DAT_TribesState.tribes[tribeIndex].targetBuildingUID = DAT_BuildingsState.buildings[buildingID].uid;
        DAT_TribesState.tribes[tribeIndex].unitStance = OpenSHC::Map::Units::Behavior::USE_DEFENSIVE;
        DAT_TribesState.tribes[tribeIndex].targetBuildingID = buildingID;
        return TRUE;
    }

}
}
