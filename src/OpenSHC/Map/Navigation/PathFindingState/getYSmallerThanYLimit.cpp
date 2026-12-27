#include "../PathFindingState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0049B330
        // FUNCTION: STRONGHOLDCRUSADER 0x0049B1C0
        BOOLEnum PathFindingState::getYSmallerThanYLimit() { return this->dirtyMinY <= this->yLimit; }

    }
}
}
