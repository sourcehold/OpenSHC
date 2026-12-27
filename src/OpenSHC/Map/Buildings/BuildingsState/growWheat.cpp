#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsStateConstants.hpp"
#include "OpenSHC/Map/Units/States/UnitState_WheatFarmer.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040CC40
        // FUNCTION: STRONGHOLDCRUSADER 0x0040CC30
        void BuildingsState::growWheat(int buildingID)
        {
            // The damage layer holds the growth stage of the wheat on the field tiles.
            // Not all stage counters are used, the compiler removes those.
            int empty = 0;
            int seeded = 0;
            int stage2To4 = 0;
            int stage5To7 = 0;
            int stage8To10 = 0;
            int growing = 0;
            int stage101 = 0;
            int stage102 = 0;
            int stage103To119 = 0;
            int stage120 = 0;
            int stage121 = 0;
            for (int i = 0; i < 36; ++i) {
                int tile = this->buildings[buildingID].tileRefs[i];
                if ((char)DAT_TileMapState.DamageLayer[tile] >= 2 && (char)DAT_TileMapState.DamageLayer[tile] < 103) {
                    ++DAT_TileMapState.DamageLayer[tile];
                }
                char stage = DAT_TileMapState.DamageLayer[tile];
                if (stage < 1) {
                    ++empty;
                } else if (stage < 2) {
                    ++seeded;
                } else if (stage < 5) {
                    ++stage2To4;
                } else if (stage < 8) {
                    ++stage5To7;
                } else if (stage < 11) {
                    ++stage8To10;
                } else if (stage < 101) {
                    ++growing;
                } else if (stage < 102) {
                    ++stage101;
                } else if (stage < 103) {
                    ++stage102;
                } else if (stage < 120) {
                    ++stage103To119;
                } else if (stage == 120) {
                    ++stage120;
                } else if (stage == 121) {
                    ++stage121;
                }
            }

            if (stage121 >= FHT_WHEAT_CUT_TILES_TO_COLLECT_SHEAF) {
                this->buildings[buildingID].farmerNextState = OpenSHC::Map::Units::States::USWF_COLLECTING_SHEAF;
                return;
            }
            if (growing >= FHT_WHEAT_GROWN_TILES_TO_HARVEST || (growing != 0 && stage120 != 0)) {
                this->buildings[buildingID].farmerNextState = OpenSHC::Map::Units::States::USWF_WALKING_TO_HARVEST;
                return;
            }
            if (stage121 != 0) {
                this->buildings[buildingID].farmerNextState = OpenSHC::Map::Units::States::USWF_COLLECTING_SHEAF;
                return;
            }
            if (empty != 0) {
                this->buildings[buildingID].farmerNextState = OpenSHC::Map::Units::States::USWF_WALKING_TO_PLOUGH;
            } else if (stage120 != 0) {
                this->buildings[buildingID].farmerNextState = OpenSHC::Map::Units::States::USWF_WALKING_TO_PLOUGH;
            } else if (stage102 != 0) {
                this->buildings[buildingID].farmerNextState = OpenSHC::Map::Units::States::USWF_WALKING_TO_PLOUGH;
            } else if (stage103To119 != 0) {
                this->buildings[buildingID].farmerNextState = OpenSHC::Map::Units::States::USWF_WALKING_TO_PLOUGH;
            } else if (seeded != 0) {
                this->buildings[buildingID].farmerNextState = OpenSHC::Map::Units::States::USWF_SOWING;
            } else {
                this->buildings[buildingID].farmerNextState = OpenSHC::Map::Units::States::USWF_GOING_TO_WORKPLACE;
            }
        }

    }
}
}
