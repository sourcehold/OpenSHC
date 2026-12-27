#include "../AIVState.func.hpp"

#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/AI/AIVStateConstants.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"

#include "OpenSHC/Globals/DAT_AIVDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace AI {

    // breadth first search from the campground for an oasis grid cell and places the farm there
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004EE180
    // FUNCTION: STRONGHOLDCRUSADER 0x004EDDF0
    BOOLEnum AIVState::findSuitableFarmLocationAndPlaceFarm(int playerID, MappersEnum farmType)
    {
        if (DAT_BuildingsState.freeBuildingSlots < AIVBC_MIN_FREE_BUILDING_SLOTS
            || DAT_GameState.playerDataArray[playerID].countFarms
                >= DAT_GameState.playerDataArray[playerID].availableOasisGridTiles) {
            return FALSE;
        }
        if (DAT_GameState.playerDataArray[playerID].algoOasisCooldown > 0) {
            --DAT_GameState.playerDataArray[playerID].algoOasisCooldown;
            return FALSE;
        }

        this->visitCount = 1;
        this->algAIndex = 0;
        this->algBIndex = 1;
        // despite its declared type, farmType holds the BuildingType of the farm
        // the original leaves mapper untouched when farmType is none of the four below
        MappersEnum mapper;
        if (farmType == Map::Buildings::BT_WHEATFARM) {
            mapper = Map::M_MAPPER_WHEATFARM;
        } else if (farmType == Map::Buildings::BT_HOPFARM) {
            mapper = Map::M_MAPPER_HOPSFARM;
        } else if (farmType == Map::Buildings::BT_APPLEFARM) {
            mapper = Map::M_MAPPER_APPLEFARM;
        } else if (farmType == Map::Buildings::BT_DAIRYFARM) {
            mapper = Map::M_MAPPER_CATTLEFARM;
        }
        int const campX = DAT_GameState.playerDataArray[playerID]
                              .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                              .xEntry
            / 5;
        this->heatMapXArray[0] = campX;
        int const campY = DAT_GameState.playerDataArray[playerID]
                              .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                              .yEntry
            / 5;
        ++this->mapExtraInfo.algorithmIterationNumber;
        this->heatMapYArray[0] = campY;
        this->heatMaps[campX][campY].algorithmIterationNumber = this->mapExtraInfo.algorithmIterationNumber;
        this->heatMaps[campX][campY].searchDistance = this->visitCount;

        while (this->algAIndex != this->algBIndex) {
            int const x = this->heatMapXArray[this->algAIndex];
            int const y = this->heatMapYArray[this->algAIndex];
            this->visitCount = this->heatMaps[x][y].searchDistance;
            if (this->visitCount > AIVRS_MAX_SEARCH_DISTANCE) {
                break;
            }
            // only the four cardinal directions
            for (int direction = 0; direction < 8; direction += 2) {
                uint const gridX
                    = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction].int_.xOffset + x;
                uint const gridY
                    = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction].int_.yOffset + y;
                if (this->heatMaps[x][y].isOutsideMap && (gridX > 79 || gridY > 79)) {
                    continue;
                }
                if (this->heatMaps[gridX][gridY].algorithmIterationNumber
                    == this->mapExtraInfo.algorithmIterationNumber) {
                    continue;
                }
                int const notInLargestArea = this->heatMaps[gridX][gridY].tilesNotPartOfLargestAreaCount;
                this->heatMaps[gridX][gridY].algorithmIterationNumber = this->mapExtraInfo.algorithmIterationNumber;
                if (notInLargestArea > AIVRS_UNUSABLE_TILES_LIMIT) {
                    continue;
                }
                this->heatMaps[gridX][gridY].searchDistance = this->visitCount + 1;
                this->heatMapXArray[this->algBIndex] = gridX;
                this->heatMapYArray[this->algBIndex] = gridY;
                ++this->algBIndex;
                if (this->algBIndex >= 6400) {
                    this->algBIndex = 0;
                }
                if (this->heatMaps[gridX][gridY].tilesNotPartOfLargestAreaCount
                    || this->heatMaps[gridX][gridY].structureCount || this->heatMaps[gridX][gridY].treeCount
                    || this->heatMaps[gridX][gridY].destructionBasedPlacementCooldown
                    || this->heatMaps[gridX][gridY].oasisScrubCount < AIVRS_MIN_OASIS_SCRUB_TILES
                    || this->heatMaps[gridX][gridY].oasisThickScrubCount < AIVRS_MIN_OASIS_THICK_SCRUB_TILES) {
                    continue;
                }
                int const xOffset
                    = DAT_AIVDefinedData.TilesSelfAndRightThree[this->mapExtraInfo.algBuildingPlacementNudge].x;
                int const yOffset
                    = DAT_AIVDefinedData.TilesSelfAndRightThree[this->mapExtraInfo.algBuildingPlacementNudge].y;
                ++this->counter;
                DAT_TileMapState.placeBuilding(playerID, xOffset + gridX * 5, yOffset + gridY * 5, mapper,
                    DAT_TileMapState.getBuildingSizeForCommandBuildingType(mapper),
                    // rotation 15 is a magic value: the building ends up with rotation 0
                    // unless DAT_TileMapState::skipPlacementCheck is set
                    15);
                if (!DAT_TileMapState.buildingPlacementFail) {
                    this->heatMaps[gridX][gridY].structureCount = 1;
                    return TRUE;
                }
            }
            ++this->algAIndex;
            if (this->algAIndex >= 6400) {
                this->algAIndex = 0;
            }
        }
        DAT_GameState.playerDataArray[playerID].algoOasisCooldown = AIVCD_FAILED_SEARCH;
        return FALSE;
    }

}
}
