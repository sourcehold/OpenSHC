#include "../TribesState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_SFXState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::Units::UnitType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005254A0
        // FUNCTION: STRONGHOLDCRUSADER 0x00525090
        void TribesState::playArcherCommandSpeech(int selectionID)
        {
            DAT_SFXState.playUnitSpeech(this->getMajorityArcherTypeEuropeanOrArabian(selectionID), 31);
        }

    }
}
}
