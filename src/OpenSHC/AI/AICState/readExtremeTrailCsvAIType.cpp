#ifdef OPENSHC_EXTREME
#include "../AICState.func.hpp"

#include "OpenSHC/OS.hpp"

#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"

namespace OpenSHC {
namespace AI {

    // Reads the name of an AI ("SK_RAT"), and returns its number, 0 for one it does not know.
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004C6F40
    int AICState::readExtremeTrailCsvAIType()
    {
        char* name = this->readExtremeTrailCsvField();
        char** aiNames = &DAT_SkirmishDefinedData.field_0xa4;
        for (int i = 0; i < 17; i++) {
            if (OS::__stricmp(name, aiNames[i]) == 0) {
                return i;
            }
        }
        return 0;
    }
}
}
#endif
