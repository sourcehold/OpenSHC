#include "../TribesState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_SFXState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::Units::UnitType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005224D0
        // FUNCTION: STRONGHOLDCRUSADER 0x00522150
        void TribesState::playTunnelerCommandSpeech()
        {
            DAT_SFXState.playUnitSpeech(OpenSHC::Map::Units::UT_TUNNELER, 39);
        }

    }
}
}
