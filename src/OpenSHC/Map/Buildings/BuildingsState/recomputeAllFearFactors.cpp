#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingsStateConstants.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        using OpenSHC::Map::Buildings::BuildingLogicalState;
        using OpenSHC::Map::Buildings::BuildingType;
        using OpenSHC::Map::Units::UnitLogicState;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040B270
        // FUNCTION: STRONGHOLDCRUSADER 0x0040B260
        void BuildingsState::recomputeAllFearFactors()
        {
            for (int p = 1; p < countof(DAT_GameState.playerDataArray); ++p) {
                DAT_GameState.playerDataArray[p].badStuffCount = 0;
                DAT_GameState.playerDataArray[p].goodStuffCount = 0;
                DAT_GameState.playerDataArray[p].fearFactorLevel = 0;
            }

            // Count the good and bad things of every player
            for (int i = 1; i < this->maxBuildingsCount; ++i) {
                // Skip unused slots (state 0) and buildings being removed
                if (this->buildings[i].logicalState == 0 || this->buildings[i].logicalState == BLS_REMOVE) {
                    continue;
                }
                int goodOrBad = 0;
                if (this->buildings[i].buildingType == BT_GALLOWS) {
                    goodOrBad = -1;
                } else if (this->buildings[i].buildingType == BT_STOCKS) {
                    goodOrBad = -1;
                } else if (this->buildings[i].buildingType == BT_WITCHHOIST) {
                    goodOrBad = -1;
                } else if (this->buildings[i].buildingType == BT_CESSPIT) {
                    goodOrBad = -1;
                } else if (this->buildings[i].buildingType == BT_BURNINGSTAKE) {
                    goodOrBad = -1;
                } else if (this->buildings[i].buildingType == BT_GIBBET) {
                    goodOrBad = -1;
                } else if (this->buildings[i].buildingType == BT_DUNGEON) {
                    goodOrBad = -1;
                } else if (this->buildings[i].buildingType == BT_STRETCHINGRACK) {
                    goodOrBad = -1;
                } else if (this->buildings[i].buildingType == BT_RACKFLOGGING) {
                    goodOrBad = -1;
                } else if (this->buildings[i].buildingType == BT_CHOPPINGBLOCK) {
                    goodOrBad = -1;
                } else if (this->buildings[i].buildingType == BT_DUNKINGSTOOL) {
                    goodOrBad = -1;
                } else if (this->buildings[i].buildingType == BT_MAYPOLE || this->buildings[i].buildingType == BT_GARDEN
                    || this->buildings[i].buildingType == BT_STATUE || this->buildings[i].buildingType == BT_SHRINE
                    || this->buildings[i].buildingType == BT_DANCINGBEAR) {
                    goodOrBad = 1;
                } else {
                    continue;
                }
                int const owner = this->buildings[i].owner;
                if (goodOrBad < 0) {
                    ++DAT_GameState.playerDataArray[owner].badStuffCount;
                } else if (goodOrBad > 0) {
                    ++DAT_GameState.playerDataArray[owner].goodStuffCount;
                }
            }

            // A larger population needs more good or bad things for the next fear factor level
            for (int p = 1; p < countof(DAT_GameState.playerDataArray); ++p) {
                int const thingsPerLevel
                    = DAT_GameState.playerDataArray[p].currentPopulation / FFLV_POPULATION_PER_STEP + 1;
                int balance
                    = DAT_GameState.playerDataArray[p].goodStuffCount - DAT_GameState.playerDataArray[p].badStuffCount;
                if (balance < 0) {
                    balance = -balance;
                    int const level = -(balance / thingsPerLevel);
                    DAT_GameState.playerDataArray[p].fearFactorLevel = level;
                    DAT_GameState.playerDataArray[p].objectsLeftUntilNextLevel
                        = thingsPerLevel - balance % thingsPerLevel;
                    if (level < -FFLV_MAX) {
                        DAT_GameState.playerDataArray[p].fearFactorLevel = -FFLV_MAX;
                    }
                } else if (balance > 0) {
                    int const level = balance / thingsPerLevel;
                    DAT_GameState.playerDataArray[p].fearFactorLevel = level;
                    DAT_GameState.playerDataArray[p].objectsLeftUntilNextLevel
                        = thingsPerLevel - balance % thingsPerLevel;
                    if (level > FFLV_MAX) {
                        DAT_GameState.playerDataArray[p].fearFactorLevel = FFLV_MAX;
                    }
                } else {
                    DAT_GameState.playerDataArray[p].objectsLeftUntilNextLevel = 0;
                }

                // Track the extremes for the final statistics while the lord is alive
                int const lordID = DAT_GameState.playerDataArray[p].lordID;
                if (lordID != 0 && DAT_GameState.playerDataArray[p].lordUID == DAT_UnitsState.units[lordID].uid
                    && DAT_UnitsState.units[lordID].logicalState == OpenSHC::Map::Units::ULS_NORMAL) {
                    if (DAT_GameState.playerDataArray[p].fearFactorLevel > 0) {
                        if (DAT_GameState.playerDataArray[p].fearFactorLevel
                            > DAT_GameSynchronyState.finalResults.finalMaxGoodThings[p]) {
                            DAT_GameSynchronyState.finalResults.finalMaxGoodThings[p]
                                = DAT_GameState.playerDataArray[p].fearFactorLevel;
                        }
                    } else if (DAT_GameState.playerDataArray[p].fearFactorLevel < 0) {
                        if (DAT_GameState.playerDataArray[p].fearFactorLevel
                            < DAT_GameSynchronyState.finalResults.finalMaxBadThings[p]) {
                            DAT_GameSynchronyState.finalResults.finalMaxBadThings[p]
                                = DAT_GameState.playerDataArray[p].fearFactorLevel;
                        }
                    }
                }
            }
        }

    }
}
}
