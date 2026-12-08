#include "../LandscapeState.func.hpp"

#include "OpenSHC/Globals/DAT_00ed31a0.hpp"
#include "OpenSHC/Globals/DAT_CurrentTreeID.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x004F20E0
    void LandscapeState::setCurrentTimeOnSomeTrees()
    {
        DAT_00ed31a0::instance = timeGetTime();
        for (DAT_CurrentTreeID::instance = 1; DAT_CurrentTreeID::instance < countof(this->trees);
            DAT_CurrentTreeID::instance++) {
            OpenSHC::Map::Trees::TreeStateEnumShort const state = this->trees[DAT_CurrentTreeID::instance].state;
            if (state != OpenSHC::Map::Trees::TSE_UNUSED && state != OpenSHC::Map::Trees::TSE_TO_BE_REMOVED) {
                this->trees[DAT_CurrentTreeID::instance].field_0x14 = DAT_00ed31a0::instance;
            }
        }
    }

}
}
