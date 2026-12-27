#include "../BuildingsState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040A030
        // FUNCTION: STRONGHOLDCRUSADER 0x0040A020
        void BuildingsState::clearBuildings()
        {
            this->structCount = 0;
            for (int buildingID = 0; buildingID < 2000; ++buildingID) {
                DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(Building), 0, &this->buildings[buildingID]);
            }
            this->maxBuildingsCount = 2000;
        }

    }
}
}
