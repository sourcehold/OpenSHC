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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00522490
        // FUNCTION: STRONGHOLDCRUSADER 0x00522110
        void TribesState::playPatrolCommandSpeech(undefined4 selectionID)
        {
            DAT_UnitsState.selectionContainsCombatUnit(1);
            DAT_SFXState.playUnitSpeech(this->getMajoritySelectedUnitType(selectionID, (int*)&selectionID), 41);
        }

    }
}
}
