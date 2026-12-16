#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADER 0x0047EEB0
    int GameSynchronyState::computeSomeHashOnUnitArray()
    {
        return DAT_DirectionAlgorithmState.computeHash(sizeof(DAT_UnitsState.units), (int*)DAT_UnitsState.units);
    }

}
}
