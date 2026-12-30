#include "../MenuModalComposition.func.hpp"

namespace OpenSHC {
namespace UI {

    // The linker keeps one of the empty bodies the original folds into Global::DoNothing (/OPT:ICF), and which
    // one depends on the whole link, so every one of them goes there (0x00469F10), not beside its constructor.
    // FUNCTION: STRONGHOLDCRUSADER 0x00469F10 FOLDED
    MenuModalComposition::~MenuModalComposition() {}

}
}
