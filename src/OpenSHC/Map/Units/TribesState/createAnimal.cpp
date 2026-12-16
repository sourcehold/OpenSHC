#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/AI/Tribes/AITribeType.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Map::MappersEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x00525BA0
        dword TribesState::createAnimal(MappersEnum animalType, uint x, uint y, int tile)
        {
            UnitType unitType = Map::Units::UT_NONE;
            int animalCount = 0;
            int tribeID = this->createTribe(0, 0);
            if (tribeID <= 0) {
                return 0;
            }
            if (x > Map::MC_MAP_XY_LIMIT_INCLUSIVE) {
                return 0;
            }
            if (y > Map::MC_MAP_XY_LIMIT_INCLUSIVE) {
                return 0;
            }
            if (DAT_ViewportRenderState.DAT_BinaryTileMap400x400[y * Map::MC_MAP_XY_LIMIT + x] == 0) {
                return 0;
            }
            int const blockingTerrain = Map::LogicHelpers::L_SEA | Map::LogicHelpers::L_BORDER
                | Map::LogicHelpers::L_BORDER_EDGE | Map::LogicHelpers::L_ROCKY | Map::LogicHelpers::L_BUILDING
                | Map::LogicHelpers::L_TREE | Map::LogicHelpers::L_RIVER | Map::LogicHelpers::L_CRENEL_VARIATIONUnk
                | Map::LogicHelpers::L_FARM_FIELD_HOP | Map::LogicHelpers::L_FARM_FIELD_DAIRY
                | Map::LogicHelpers::L_MOAT;
            int const logicTile = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
            if (animalType == Map::M_MAPPER_DEER) {
                if (DAT_TileMapState.LogicLayer[logicTile] & blockingTerrain) {
                    return 0;
                }
                this->tribes[tribeID].tribeType = AI::Tribes::AITT_DEER;
                unitType = Map::Units::UT_ANTELOPESHDEER;
                animalCount = (SEC_RNG.currentNumber2 & 3) + 9;
            } else if (animalType == Map::M_MAPPER_LION) {
                if (DAT_TileMapState.LogicLayer[logicTile] & blockingTerrain) {
                    return 0;
                }
                this->tribes[tribeID].tribeType = AI::Tribes::AITT_LION;
                unitType = Map::Units::UT_LIONSHWOLF;
                animalCount = (SEC_RNG.currentNumber2 & 1) + 3;
            } else if (animalType == Map::M_MAPPER_RABBIT) {
                if (DAT_TileMapState.LogicLayer[logicTile] & blockingTerrain) {
                    return 0;
                }
                this->tribes[tribeID].tribeType = AI::Tribes::AITT_RABBIT;
                unitType = Map::Units::UT_RABBIT;
                animalCount = (SEC_RNG.currentNumber2 & 7) + 14;
            } else if (animalType == Map::M_MAPPER_CAMEL) {
                if (DAT_TileMapState.LogicLayer[logicTile] & blockingTerrain) {
                    return 0;
                }
                this->tribes[tribeID].tribeType = AI::Tribes::AITT_CAMEL;
                unitType = Map::Units::UT_CAMELSHBEAR;
                animalCount = (SEC_RNG.currentNumber2 & 3) + 2;
            } else {
                if (animalType == Map::M_MAPPER_CROW_SEAGULL) {
                    DAT_LandscapeState.markNearbyTreesAsCrowTargets(x, y);
                    return 0;
                }
                if (animalType == Map::M_MAPPER_SEAGULL) {
                    if (!(DAT_TileMapState.LogicLayer[logicTile] & Map::LogicHelpers::L_SEA)) {
                        return 0;
                    }
                    DAT_EntityState.createSeagull(x * 8, y * 8);
                    return 0;
                }
            }
            for (int spawnIndex = 0; spawnIndex < animalCount; ++spawnIndex) {
                uint const unitID = DAT_UnitsState.spawnUnit(0, 0, x * 8, y * 8, tile, unitType);
                if (unitID != 0) {
                    this->addUnitToTribe(unitID, tribeID);
                    DAT_UnitsState.units[unitID].substate = DAT_UnitsState.units[unitID].fixedRng & 3;
                    if (unitType == Map::Units::UT_ANTELOPESHDEER) {
                        byte const rngValue = DAT_UnitsState.units[unitID].fixedRng & 7;
                        DAT_UnitsState.units[unitID].antelopeBasedRngValue = rngValue;
                        if (rngValue == 3) {
                            DAT_UnitsState.units[unitID].antelopeBasedRngValue = 1;
                        } else if (rngValue == 4) {
                            DAT_UnitsState.units[unitID].antelopeBasedRngValue = 1;
                        } else if (rngValue == 5) {
                            DAT_UnitsState.units[unitID].antelopeBasedRngValue = 1;
                        } else if (rngValue == 6 || rngValue == 7) {
                            DAT_UnitsState.units[unitID].antelopeBasedRngValue = 2;
                        }
                        if (spawnIndex == 0) {
                            DAT_UnitsState.units[unitID].antelopeBasedRngValue = 0;
                        } else if (spawnIndex == 1 || spawnIndex == 2) {
                            DAT_UnitsState.units[unitID].antelopeBasedRngValue = 1;
                        }
                    }
                    DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown = 32;
                }
            }
            short const herdSize = this->tribes[tribeID].size;
            this->tribes[tribeID].herdMinSize = herdSize / 2;
            if (animalType == Map::M_MAPPER_LION) {
                this->tribes[tribeID].herdMaxSize = herdSize;
                this->storeLionXAndYInMapInfo(x, y);
            } else {
                this->tribes[tribeID].herdMaxSize = herdSize * 2;
                if (animalType == Map::M_MAPPER_DEER) {
                    this->storeDeerXAndYinMapInfo(x, y);
                } else if (animalType == Map::M_MAPPER_RABBIT) {
                    this->setRabbitSpawnXY(x, y);
                } else if (animalType == Map::M_MAPPER_CAMEL) {
                    this->setCamelSpawnXY(x, y);
                }
            }
            return tribeID;
        }

    }
}
}
