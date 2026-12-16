#include "../TileMapState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/Enums/BuildingTilePlacementResult.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Buildings::Enums::BTPR_BLOCKED;

    using OpenSHC::Map::LogicHelpers::L_BORDER;
    using OpenSHC::Map::LogicHelpers::L_BORDER_EDGE;
    using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_APPLE;

    // FUNCTION: STRONGHOLDCRUSADER 0x005160C0
    BOOLEnum TileMapState::prepareAreaForBuildingPlacement(
        int playerID, uint x, uint y, MappersEnumShort commandBuildingType, int buildingWidthOrHeight)
    {
        BOOLEnum result = FALSE;
        this->storeMinAndMaxHeightOfArea(x, y, buildingWidthOrHeight);

        int index = 0;
        do {
            this->getBuildingSizeIndexMappingData(index, buildingWidthOrHeight);
            uint const tileY = y + this->buildingY;
            uint const tileX = x + this->buildingX;
            if (tileX > MC_MAP_XY_LIMIT_INCLUSIVE) {
                return FALSE;
            }
            if (tileY > MC_MAP_XY_LIMIT_INCLUSIVE) {
                return FALSE;
            }
            if (DAT_ViewportRenderState.DAT_BinaryTileMap400x400[tileY * MC_MAP_XY_LIMIT + tileX] == 0) {
                return FALSE;
            }
            int const tile
                = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
            if ((this->LogicLayer[tile] & (L_BORDER | L_BORDER_EDGE)) != 0) {
                return FALSE;
            }
            if (this->isBuildingPlacementAllowedAtTile(tile, playerID, (MappersEnum)commandBuildingType, TRUE)
                == BTPR_BLOCKED) {
                return FALSE;
            }
            index++;
        } while (index < this->constructionTileCount);

        index = 0;
        do {
            this->getBuildingSizeIndexMappingData(index, buildingWidthOrHeight);
            int const tile
                = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + x + this->buildingX;
            int buildingID = DAT_TileMapState.BuildingLayer[tile];
            if (buildingID != 0) {
                if (DAT_BuildingsState.buildings[buildingID].buildingType == OpenSHC::Map::Buildings::BT_WOODCUTTERSHUT
                    || DAT_BuildingsState.buildings[buildingID].buildingType == OpenSHC::Map::Buildings::BT_OXTETHER
                    || DAT_BuildingsState.buildings[buildingID].buildingType == OpenSHC::Map::Buildings::BT_QUARRY
                    || DAT_BuildingsState.buildings[buildingID].buildingType == OpenSHC::Map::Buildings::BT_IRONMINE
                    || DAT_BuildingsState.buildings[buildingID].buildingType == OpenSHC::Map::Buildings::BT_WHEATFARM
                    || DAT_BuildingsState.buildings[buildingID].buildingType == OpenSHC::Map::Buildings::BT_HOPFARM
                    || DAT_BuildingsState.buildings[buildingID].buildingType == OpenSHC::Map::Buildings::BT_APPLEFARM
                    || DAT_BuildingsState.buildings[buildingID].buildingType == OpenSHC::Map::Buildings::BT_DAIRYFARM) {
                    DAT_BuildingsState.giveBackResourceForDestroyedBuilding(buildingID, playerID, 50);
                    DAT_TileMapState.clearBuildingFromTerrain(buildingID);
                    DAT_GameState.updatePrimaryBuildingPlayerDataReferences(buildingID);
                    DAT_LowLevelMemory.fillMemory_ByteValue(
                        sizeof(DAT_BuildingsState.buildings[buildingID]), 0, &DAT_BuildingsState.buildings[buildingID]);
                    result = TRUE;
                }
            } else if ((DAT_TileMapState.LogicLayer[tile] & L_FARM_FIELD_APPLE) != 0) {
                buildingID = DAT_BuildingsState.getFarmThatHasTile(tile);
                if (buildingID != 0) {
                    DAT_BuildingsState.giveBackResourceForDestroyedBuilding(buildingID, playerID, 50);
                    DAT_TileMapState.clearBuildingFromTerrain(buildingID);
                    DAT_GameState.updatePrimaryBuildingPlayerDataReferences(buildingID);
                    DAT_LowLevelMemory.fillMemory_ByteValue(
                        sizeof(DAT_BuildingsState.buildings[buildingID]), 0, &DAT_BuildingsState.buildings[buildingID]);
                    result = TRUE;
                }
            }
            index++;
        } while (index < this->constructionTileCount);
        return result;
    }

}
}
