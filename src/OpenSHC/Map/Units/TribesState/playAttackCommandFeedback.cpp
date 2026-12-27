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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00522410
        // FUNCTION: STRONGHOLDCRUSADER 0x00522090
        void TribesState::playAttackCommandFeedback(int tribeID)
        {
            DAT_UnitsState.selectionContainsCombatUnit(1);
            // volatile: a plain copy is read before the first call or costs an extra move
            int const selectionTribeID = *(int volatile*)&tribeID;
            UnitType unitType = this->getMajoritySelectedUnitType(selectionTribeID, &tribeID);
            if (unitType == Map::Units::UT_S_BATTERINGRAM || unitType == Map::Units::UT_S_CATAPULT
                || unitType == Map::Units::UT_S_TREBUCHET || unitType == Map::Units::UT_S_MANGONEL
                || unitType == Map::Units::UT_S_BALLISTA || unitType == Map::Units::UT_S_FBALLISTA) {
                this->playUnitMoveSpeech(DAT_TribesState.DAT_CurrentTribeID);
                this->playUnitSelectionSound(selectionTribeID);
            } else {
                DAT_SFXState.playUnitSpeech(unitType, 21);
                if (unitType != Map::Units::UT_E_ENGINEER) {
                    this->playUnitSelectionSound(selectionTribeID);
                }
            }
        }

    }
}
}
