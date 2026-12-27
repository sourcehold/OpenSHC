#include "../TileMapState.func.hpp"

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00505260
    // FUNCTION: STRONGHOLDCRUSADER 0x00504EE0
    void TileMapState::updateBuildingPlacementRotationPreview(int x, int y)
    {
        BOOLEnum const previousPlacementFail = this->buildingPlacementFail;
        this->buildingPlacementFail = FALSE;
        this->determineBuildingPlacementRotation(x, y);
        this->buildingPlacementFail = previousPlacementFail;
    }

}
}
