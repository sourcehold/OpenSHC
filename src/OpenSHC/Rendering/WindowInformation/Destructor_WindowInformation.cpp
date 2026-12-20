#include "../WindowInformation.func.hpp"

namespace OpenSHC {
namespace Rendering {

    // The linker keeps this copy of every empty function's body (/OPT:ICF), so it goes where the original has the
    // body, Global::DoNothing (0x00469F10), not beside the constructor.
    // FUNCTION: STRONGHOLDCRUSADER 0x00469F10 FOLDED
    WindowInformation::~WindowInformation() {}

}
}
