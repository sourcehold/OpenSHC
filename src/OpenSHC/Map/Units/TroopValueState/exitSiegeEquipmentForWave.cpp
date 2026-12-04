#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/AI/Tribes/AITribeType.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using AI::Tribes::AITribeType;

        // FUNCTION: STRONGHOLDCRUSADER 0x0051BD10
        void TroopValueState::exitSiegeEquipmentForWave(int wave)
        {
            for (int _tribeID = 1; _tribeID < countof(DAT_TribesState::instance.tribes); ++_tribeID) {
                // 19 to 24 are the siege equipment tribe types; 19 to 21 have no AITribeType name yet.
                if (DAT_TribesState::instance.tribes[_tribeID].tribeState
                    && DAT_TribesState::instance.tribes[_tribeID].attackWave == wave
                    && (DAT_TribesState::instance.tribes[_tribeID].tribeType == (AITribeType)19
                        || DAT_TribesState::instance.tribes[_tribeID].tribeType == (AITribeType)20
                        || DAT_TribesState::instance.tribes[_tribeID].tribeType == (AITribeType)21
                        || DAT_TribesState::instance.tribes[_tribeID].tribeType == AI::Tribes::AITT_CATAPULT
                        || DAT_TribesState::instance.tribes[_tribeID].tribeType == AI::Tribes::AITT_TREBUCHET
                        || DAT_TribesState::instance.tribes[_tribeID].tribeType == AI::Tribes::AITT_FIRE_BALLISTA)) {
                    for (int _tribeUnitIndex = 0; _tribeUnitIndex < DAT_TribesState::instance.tribes[_tribeID].size;) {
                        int const _unitID = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe,
                            DAT_TribesState::ptr)(_tribeID, _tribeUnitIndex);
                        _tribeUnitIndex++;
                        if (DAT_UnitsState::instance.units[_unitID].logicalState == Map::Units::ULS_NORMAL
                            && DAT_UnitsState::instance.units[_unitID].dying == 0) {
                            MACRO_CALL_MEMBER(Map::Units::TribesState_Func::giveTribeAnInstruction,
                                DAT_TribesState::ptr)(_tribeID, Map::Units::UIT_EXIT_SIEGE_EQUIPMENT, _unitID,
                                DAT_UnitsState::instance.units[_unitID].uid, 0);
                            DAT_UnitsState::instance.units[_unitID].state.generic = Map::Units::States::US_DISAPPEAR;
                        }
                    }
                }
            }
        }

    }
}
}
