#include "../TribesState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x00522090
        void TribesState::playAttackCommandFeedback(int tribeID)
        {
            MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::selectionContainsCombatUnit, DAT_UnitsState::ptr)(1);
            // The volatile read keeps the copy a load of its own, made after the first call: a plain copy is
            // loaded before the call (quick_diff 0.98) or routed through eax (0.89).
            int const selectionTribeID = *(int volatile*)&tribeID;
            UnitType unitType = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getMajoritySelectedUnitType, this)(
                selectionTribeID, &tribeID);
            if (unitType == Map::Units::UT_S_BATTERINGRAM || unitType == Map::Units::UT_S_CATAPULT
                || unitType == Map::Units::UT_S_TREBUCHET || unitType == Map::Units::UT_S_MANGONEL
                || unitType == Map::Units::UT_S_BALLISTA || unitType == Map::Units::UT_S_FBALLISTA) {
                MACRO_CALL_MEMBER(Map::Units::TribesState_Func::playUnitMoveSpeech, this)(
                    DAT_TribesState::instance.DAT_CurrentTribeID);
                MACRO_CALL_MEMBER(Map::Units::TribesState_Func::playUnitSelectionSound, this)(selectionTribeID);
            } else {
                MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeech, DAT_SFXState::ptr)(unitType, 21);
                if (unitType != Map::Units::UT_E_ENGINEER) {
                    MACRO_CALL_MEMBER(Map::Units::TribesState_Func::playUnitSelectionSound, this)(selectionTribeID);
                }
            }
        }

    }
}
}
