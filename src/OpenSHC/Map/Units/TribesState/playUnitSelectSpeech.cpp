#include "../TribesState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::Units::UnitType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00522230
        // FUNCTION: STRONGHOLDCRUSADER 0x00521EB0
        void TribesState::playUnitSelectSpeech(undefined4 selectionID)
        {
            DAT_UnitsState.selectionContainsCombatUnit(1);
            UnitType const unitType = this->getMajoritySelectedUnitType(selectionID, (int*)&selectionID);
            // three arms with the same call: the compiler merges them and drops both tests, but only
            // after it has placed the restore of esi at the end of the block before the first test,
            // so `pop esi` sits between the two calls (range tests, an equality test would put the
            // tested constant in its arm)
            if (unitType > 5) {
                DAT_SFXState.playUnitSpeech(unitType, 11);
            } else if (unitType > 2) {
                DAT_SFXState.playUnitSpeech(unitType, 11);
            } else {
                DAT_SFXState.playUnitSpeech(unitType, 11);
            }
        }

    }
}
}
