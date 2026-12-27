#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingsStateConstants.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040D0A0
        // FUNCTION: STRONGHOLDCRUSADER 0x0040D090
        void BuildingsState::harmWheatFarmsOfPlayer(int playerID)
        {
            for (int buildingID = 0; buildingID < this->maxBuildingsCount; ++buildingID) {
                if (this->buildings[buildingID].logicalState != 0 && this->buildings[buildingID].owner == playerID
                    && this->buildings[buildingID].buildingType == BT_WHEATFARM) {
                    for (int tileIndex = 0; tileIndex != 36; ++tileIndex) {
                        int const tile = this->buildings[buildingID].tileRefs[tileIndex];
                        DAT_TileMapState.DamageLayer[tile] = (char)DAT_TileMapState.DamageLayer[tile] < 8 ? 0 : 101;
                    }
                    this->buildings[buildingID].growCounter = FDEV_WHEAT_GROW_COUNTER;
                    this->buildings[buildingID].farmerNextState = 2;
                }
            }
        }

    }
}
}
