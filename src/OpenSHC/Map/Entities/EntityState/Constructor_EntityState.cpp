#include "../EntityState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADER 0x00403980
        EntityState::EntityState()
        {
            this->classConstructionTime = timeGetTime();
            this->clearEntityArrayAndSeagullArray();
            this->fireCount = 0;
        }

    }

}
}
