#include "../BuildingsState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041A7B0
        // FUNCTION: STRONGHOLDCRUSADER 0x0041A7A0
        void BuildingsState::destroyBuilding(int buildingID)
        {
            this->buildings[buildingID].logicalState = BLS_REMOVE;
            if (DAT_TileMapState.showNoRubbleWhenDestroyingBuilding == 0) {
                this->buildings[buildingID].noRubble = 1;
            }
            if (this->buildings[buildingID].buildingType == BT_SIGNPOST) {
                this->destroySignpostData(buildingID);
            }
            if (this->isFearFactorBuilding(buildingID)) {
                DAT_BuildingsState.recomputeAllFearFactors();
            }
            if (this->isReligiousBuilding(buildingID) != FALSE) {
                DAT_GameState.recomputeReligionBonuses();
            }
            int const linkedUID = this->buildings[buildingID].uidWhenPlaced;
            if (linkedUID != 0) {
                for (int otherID = 1; otherID < this->maxBuildingsCount; ++otherID) {
                    if (this->buildings[otherID].logicalState != 0
                        && this->buildings[otherID].uidWhenPlaced == linkedUID) {
                        this->buildings[otherID].logicalState = BLS_REMOVE;
                        if (DAT_TileMapState.showNoRubbleWhenDestroyingBuilding == 0) {
                            this->buildings[otherID].noRubble = 1;
                        }
                    }
                }
            }
            DAT_TileMapState.showNoRubbleWhenDestroyingBuilding = 0;
        }

    }
}
}
