#include "../Entities.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004038B0
    // FUNCTION: STRONGHOLDCRUSADER 0x004038A0
    void Entities::VersionUpgradeSetCurrentEntityID3000() { DAT_CurrentEntityID = OPENSHC_MAX_ENTITIES; }

}
}
