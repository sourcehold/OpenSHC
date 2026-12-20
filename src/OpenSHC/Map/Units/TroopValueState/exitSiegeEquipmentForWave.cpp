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
        using Map::Units::UnitInstructionType;
        using Map::Units::UnitLogicState;
        using Map::Units::States::UnitState;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051C090
        // FUNCTION: STRONGHOLDCRUSADER 0x0051BD10
        void TroopValueState::exitSiegeEquipmentForWave(int wave)
        {
            for (int _tribeID = 1; _tribeID < OPENSHC_MAX_TRIBES; ++_tribeID) {
                if (DAT_TribesState.tribes[_tribeID].tribeState && DAT_TribesState.tribes[_tribeID].attackWave == wave
                    && (DAT_TribesState.tribes[_tribeID].tribeType == (AITribeType)0x13
                        || DAT_TribesState.tribes[_tribeID].tribeType == (AITribeType)0x14
                        || DAT_TribesState.tribes[_tribeID].tribeType == (AITribeType)0x15
                        || DAT_TribesState.tribes[_tribeID].tribeType == (AITribeType)0x16
                        || DAT_TribesState.tribes[_tribeID].tribeType == (AITribeType)0x17
                        || DAT_TribesState.tribes[_tribeID].tribeType == (AITribeType)0x18)) {
                    for (int _tribeUnitIndex = 0; _tribeUnitIndex < DAT_TribesState.tribes[_tribeID].size;) {
                        int const _unitID = DAT_TribesState.getUnitIDForIndexInTribe(_tribeID, _tribeUnitIndex);
                        _tribeUnitIndex++;
                        if (DAT_UnitsState.units[_unitID].logicalState == Map::Units::ULS_NORMAL
                            && DAT_UnitsState.units[_unitID].dying == 0) {
                            DAT_TribesState.giveTribeAnInstruction(_tribeID, Map::Units::UIT_EXIT_SIEGE_EQUIPMENT,
                                _unitID, DAT_UnitsState.units[_unitID].uid, 0);
                            DAT_UnitsState.units[_unitID].state.generic = Map::Units::States::US_DISAPPEAR;
                        }
                    }
                }
            }
        }

    }
}
}
