#include "../BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040BFE0
        // FUNCTION: STRONGHOLDCRUSADER 0x0040BFD0
        BuildingType BuildingsState::getBuildingStorageTypeForResourceType(ResourceType resourceType)
        {
            return (BuildingType)DAT_BuildingDefinedData.StorageBuildingTypeArray[resourceType];
        }

    }
}
}
