#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::Units::TribesState;

        // FUNCTION: STRONGHOLDCRUSADER 0x00521180
        TribesState::TribesState()
        {
            this->constructorTime = timeGetTime();
            this->clans = 0;
            this->fcn_mtribe = 0;
            this->highestActiveTribeID = 1;
        }

        // The original folds this empty body with every other empty function into Global::DoNothing (0x00469F10).
        // FUNCTION: STRONGHOLDCRUSADER 0x00469F10 FOLDED
        TribesState::~TribesState() {}

    }

}
}
