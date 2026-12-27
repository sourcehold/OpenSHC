#include "../HoveredState.func.hpp"

#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/MappersEnumInt.hpp"

namespace OpenSHC {
namespace UI {

    using OpenSHC::Map::MappersEnum;
    using OpenSHC::Map::MappersEnumInt;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00501440
    // FUNCTION: STRONGHOLDCRUSADER 0x005010C0
    void HoveredState::clearHoveredState()
    {
        for (int i = 0; i < 20; ++i) {
            this->elements[i].type = OpenSHC::Map::M_MAPPER_NULL;
        }
    }

}
}
