#include "../AICState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CFC60
    // FUNCTION: STRONGHOLDCRUSADER 0x004CFA10
    void AICState::addRallyPointForTribe(int tribeID)
    {
        DAT_TribesState.tribes[tribeID].rallyPointCount = 0;
        for (int unitID = 1; unitID < countof(DAT_UnitsState.units); unitID++) {
            if (DAT_UnitsState.units[unitID].logicalState == OpenSHC::Map::Units::ULS_INVISIBLE)
                continue;
            if (DAT_GameState.getTeamsDifferent(
                    DAT_TribesState.tribes[tribeID].owner, DAT_UnitsState.units[unitID].owner))
                continue;
            if (DAT_UnitsState.units[unitID].unitType != OpenSHC::Map::Units::UT_S_CATAPULT
                && DAT_UnitsState.units[unitID].unitType != OpenSHC::Map::Units::UT_S_TREBUCHET
                && DAT_UnitsState.units[unitID].unitType != OpenSHC::Map::Units::UT_S_FBALLISTA)
                continue;
            if (DAT_UnitsState.units[unitID].unknownSiegeTentRelated02 != 3)
                continue;

            DAT_PathFindingState.computeNextRallyPointDestination(
                -1, DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y);
            DAT_TribesState.tribes[tribeID].rallyPointArray[DAT_TribesState.tribes[tribeID].rallyPointCount][0]
                = DAT_PathFindingState.ALG_ResultX;
            DAT_TribesState.tribes[tribeID].rallyPointArray[DAT_TribesState.tribes[tribeID].rallyPointCount][1]
                = DAT_PathFindingState.ALG_ResultY;
            DAT_TribesState.tribes[tribeID].rallyPointCount++;
            if (DAT_TribesState.tribes[tribeID].rallyPointCount >= 9)
                break;
        }

        if (DAT_TribesState.tribes[tribeID].currentRallyPointIndex < 0)
            DAT_TribesState.tribes[tribeID].currentRallyPointIndex = 0;
        if (DAT_TribesState.tribes[tribeID].currentRallyPointIndex >= DAT_TribesState.tribes[tribeID].rallyPointCount)
            DAT_TribesState.tribes[tribeID].currentRallyPointIndex = 0;
    }

}
}
