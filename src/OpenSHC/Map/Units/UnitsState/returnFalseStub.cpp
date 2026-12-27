#include "../UnitsState.func.hpp"

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005334B0
        // FUNCTION: STRONGHOLDCRUSADER 0x00533090
        BOOLEnum UnitsState::returnFalseStub(int unitID) { return FALSE; }

    }
}
}
