#include "../EditScenario.func.hpp"

#include "OpenSHC/Map/MapPropertiesState.func.hpp"

#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x004B8200
        void EditScenario::SumUnitPoints() { DAT_MapPropertiesState.sumUnitPoints(); }

    }
}
}
