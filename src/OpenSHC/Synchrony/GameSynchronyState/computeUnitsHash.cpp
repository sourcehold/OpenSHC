#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047F080
    // FUNCTION: STRONGHOLDCRUSADER 0x0047EEB0
    int GameSynchronyState::computeUnitsHash()
    {
        return DAT_DirectionAlgorithmState.computeHash(sizeof(DAT_UnitsState.units), (int*)DAT_UnitsState.units);
    }

}
}
