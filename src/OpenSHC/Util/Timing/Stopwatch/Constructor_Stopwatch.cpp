#include "../Stopwatch.func.hpp"

namespace OpenSHC {
namespace Util {
    namespace Timing {

        // FUNCTION: STRONGHOLDCRUSADER 0x0046CEC0
        Stopwatch::Stopwatch()
        {
            this->running_0x4 = FALSE;
            this->duration_0x0 = 0;
        }

        // The original folds this empty body with every other empty function into Global::DoNothing (0x00469F10).
        // FUNCTION: STRONGHOLDCRUSADER 0x00469F10 FOLDED
        Stopwatch::~Stopwatch() {}

    }

}
}
