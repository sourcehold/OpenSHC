#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::Units::TribesState;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00521500
        // FUNCTION: STRONGHOLDCRUSADER 0x00521180
        TribesState::TribesState()
        {
            this->constructorTime = timeGetTime();
            this->clans = 0;
            this->fcn_mtribe = 0;
            this->highestActiveTribeID = 1;
        }

    }

}
}
