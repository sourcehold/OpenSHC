#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CFD70
    // FUNCTION: STRONGHOLDCRUSADER 0x004CFB20
    void AICState::disbandAIPlayerSiegeUnits(int playerID)
    {
        for (int unitID = 1; unitID < countof(DAT_UnitsState.units); unitID++) {
            if (DAT_UnitsState.units[unitID].logicalState == OpenSHC::Map::Units::ULS_INVISIBLE)
                continue;
            if (DAT_UnitsState.units[unitID].owner != playerID)
                continue;
            if (DAT_UnitsState.units[unitID].unitType != OpenSHC::Map::Units::UT_S_CATAPULT
                && DAT_UnitsState.units[unitID].unitType != OpenSHC::Map::Units::UT_S_TREBUCHET
                && DAT_UnitsState.units[unitID].unitType != OpenSHC::Map::Units::UT_S_TOWER
                && DAT_UnitsState.units[unitID].unitType != OpenSHC::Map::Units::UT_S_BATTERINGRAM
                && DAT_UnitsState.units[unitID].unitType != OpenSHC::Map::Units::UT_S_SHIELD
                && DAT_UnitsState.units[unitID].unitType != OpenSHC::Map::Units::UT_S_FBALLISTA)
                continue;
            if (DAT_UnitsState.units[unitID].unknownSiegeTentRelated02 != 3)
                continue;
            if (DAT_UnitsState.units[unitID].aiUnitBehaviourType == OpenSHC::AI::AIUBT_SIEGE_01)
                continue;

            DAT_TribesState.giveTribeAnInstruction(DAT_UnitsState.units[unitID].tribeID,
                OpenSHC::Map::Units::UIT_EXIT_SIEGE_EQUIPMENT, unitID, DAT_UnitsState.units[unitID].uid, 0);
            DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
        }
    }

}
}
