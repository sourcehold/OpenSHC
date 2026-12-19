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

        // FUNCTION: STRONGHOLDCRUSADER 0x00521EB0
        void TribesState::playUnitSelectSpeech(undefined4 selectionID)
        {
            DAT_UnitsState.selectionContainsCombatUnit(1);
            UnitType const unitType = this->getMajoritySelectedUnitType(selectionID, (int*)&selectionID);
            DAT_SFXState.playUnitSpeech(unitType, 11);
        }

    }
}
}
