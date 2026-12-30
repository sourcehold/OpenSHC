#ifdef OPENSHC_EXTREME
#include "../AICState.func.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004C6F30
    int AICState::readExtremeTrailCsvNumber() { return atoi(this->readExtremeTrailCsvField()); }
}
}
#endif
