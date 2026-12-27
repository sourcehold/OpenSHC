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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005224E0
        // FUNCTION: STRONGHOLDCRUSADER 0x00522160
        void TribesState::playWorkCommandSpeech(undefined4 selectionID)
        {
            DAT_UnitsState.selectionContainsCombatUnit(1);
            DAT_SFXState.playUnitSpeech(this->getMajoritySelectedUnitType(selectionID, (int*)&selectionID), 36);
        }

    }
}
}
