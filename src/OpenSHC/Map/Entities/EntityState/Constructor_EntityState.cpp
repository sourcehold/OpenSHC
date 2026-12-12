#include "../EntityState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADER 0x00403980
        EntityState::EntityState()
        {
            this->classConstructionTime = timeGetTime();
            MACRO_CALL_MEMBER(EntityState_Func::clearEntityArrayAndSeagullArray, this)();
            this->fireCount = 0;
        }

        // The original folds this empty body with every other empty function into Global::DoNothing (0x00469F10).
        // FUNCTION: STRONGHOLDCRUSADER 0x00469F10 FOLDED
        EntityState::~EntityState() {}

    }

}
}
