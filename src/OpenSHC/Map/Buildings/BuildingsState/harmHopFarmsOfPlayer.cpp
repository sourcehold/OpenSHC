#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingsStateConstants.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040EF50
        // FUNCTION: STRONGHOLDCRUSADER 0x0040EF40
        void BuildingsState::harmHopFarmsOfPlayer(int param_1)
        {
            for (int buildingID = 0; buildingID < this->maxBuildingsCount; ++buildingID) {
                if (this->buildings[buildingID].logicalState != 0 && this->buildings[buildingID].owner == param_1
                    && this->buildings[buildingID].buildingType == BT_HOPFARM) {
                    for (int tileIndex = 0; tileIndex != 24; ++tileIndex) {
                        int const tile = this->buildings[buildingID].tileRefs[tileIndex];
                        DAT_TileMapState.DamageLayer[tile] = (char)DAT_TileMapState.DamageLayer[tile] < 6 ? 0 : 28;
                    }
                    this->buildings[buildingID].growCounter = FDEV_HOPS_GROW_COUNTER;
                    this->buildings[buildingID].farmerNextState = 2;
                }
            }
        }

    }
}
}
