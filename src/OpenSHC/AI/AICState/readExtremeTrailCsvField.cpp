#ifdef OPENSHC_EXTREME
#include "../AICState.func.hpp"

#include "OpenSHC/OS.hpp"

#include "OpenSHC/Globals/DAT_ExtremeTrailCsvField.hpp"

namespace OpenSHC {
namespace AI {

    // Returns the next field of extremetrail.csv: the characters up to the next comma or the end of the line, without
    // the quotes, the line feeds, and the spaces outside quotes.
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004C6EA0
    char* AICState::readExtremeTrailCsvField()
    {
        OS::_memset(DAT_ExtremeTrailCsvField, 0, sizeof(DAT_ExtremeTrailCsvField));
        int length = 0;
        bool quoted = false;
        while (this->extremeTrailCsvPosition < this->extremeTrailCsvSize) {
            char c = this->extremeTrailCsv[this->extremeTrailCsvPosition++];
            if (c == '\n') {
                continue;
            }
            if (c == '"') {
                quoted = !quoted;
                continue;
            }
            if (c == ',') {
                if (!quoted) {
                    return DAT_ExtremeTrailCsvField;
                }
            } else {
                if (c == '\r') {
                    return DAT_ExtremeTrailCsvField;
                }
                if ((c == ' ' || c == '\a') && !quoted) {
                    continue;
                }
            }
            DAT_ExtremeTrailCsvField[length++] = c;
        }
        return DAT_ExtremeTrailCsvField;
    }
}
}
#endif
