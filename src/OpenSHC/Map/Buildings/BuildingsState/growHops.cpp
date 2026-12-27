#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsStateConstants.hpp"
#include "OpenSHC/Map/Units/States/UnitState_HopsFarmer.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040EC00
        // FUNCTION: STRONGHOLDCRUSADER 0x0040EBF0
        void BuildingsState::growHops(int buildingID)
        {
            // The damage layer holds the growth stage of the hops on the field tiles
            int empty = 0;
            int young = 0;
            int growing = 0;
            int grown = 0;
            int ripe = 0;
            for (int i = 0; i < 24; ++i) {
                int tile = this->buildings[buildingID].tileRefs[i];
                if ((char)DAT_TileMapState.DamageLayer[tile] >= 2) {
                    if ((char)DAT_TileMapState.DamageLayer[tile] > 84) {
                        DAT_TileMapState.DamageLayer[tile] = 0;
                    } else if ((char)DAT_TileMapState.DamageLayer[tile] < 80
                        && (char)DAT_TileMapState.DamageLayer[tile] >= 32) {
                        DAT_TileMapState.DamageLayer[tile] = 0;
                    } else {
                        ++DAT_TileMapState.DamageLayer[tile];
                    }
                }
                char stage = DAT_TileMapState.DamageLayer[tile];
                if (stage < 2) {
                    ++empty;
                } else if (stage < 14) {
                    ++young;
                } else if (stage < 28) {
                    ++growing;
                } else if (stage <= 80) {
                    ++grown;
                } else {
                    ++ripe;
                }
            }

            if (growing >= FHT_HOPS_GROWN_TILES_TO_HARVEST) {
                this->buildings[buildingID].farmerNextState = OpenSHC::Map::Units::States::USHF_WALKING_TO_HARVEST;
                return;
            }
            if (growing != 0 && ripe != 0) {
                this->buildings[buildingID].farmerNextState = OpenSHC::Map::Units::States::USHF_WALKING_TO_HARVEST;
                return;
            }
            this->buildings[buildingID].farmerNextState = empty != 0
                ? OpenSHC::Map::Units::States::USHF_WALKING_TO_PLANT
                : OpenSHC::Map::Units::States::USHF_GOING_TO_WORKPLACE;
        }

    }
}
}
