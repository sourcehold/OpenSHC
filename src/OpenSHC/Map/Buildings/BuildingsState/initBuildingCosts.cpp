#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingCostResource.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00419790
        // FUNCTION: STRONGHOLDCRUSADER 0x00419780
        void BuildingsState::initBuildingCosts()
        {
            for (int i = 0; i < countof(this->buildingCosts); ++i) {
                this->buildingCosts[i].requiredWood = DAT_BuildingDefinedData.BuildingCost[i][BCR_WOOD];
                this->buildingCosts[i].requiredStone_0x4 = DAT_BuildingDefinedData.BuildingCost[i][BCR_STONE];
                this->buildingCosts[i].requiredIron_0x8 = DAT_BuildingDefinedData.BuildingCost[i][BCR_IRON];
                this->buildingCosts[i].requiredPitch_0xc = DAT_BuildingDefinedData.BuildingCost[i][BCR_PITCH];
                this->buildingCosts[i].requiredGold = DAT_BuildingDefinedData.BuildingCost[i][BCR_GOLD];
            }
        }

    } // namespace Buildings
} // namespace Map
} // namespace OpenSHC
