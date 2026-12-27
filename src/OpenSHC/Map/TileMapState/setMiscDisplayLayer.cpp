#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/LogicHelpers/MiscDisplay.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::MD_BUILDING_MAIN_TILE;
    using OpenSHC::Map::LogicHelpers::MD_BUILDING_OVERLAY_TILE;
    using OpenSHC::Map::LogicHelpers::MD_BUILDING_TILES;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004FB440
    // FUNCTION: STRONGHOLDCRUSADER 0x004FB0C0
    void TileMapState::setMiscDisplayLayer(int buildingID)
    {
        int const rotation = this->mapOrientation / 2;
        if (DAT_BuildingsState.buildings[buildingID].hasMiscDisplayAndAnimation == 0) {
            return;
        }

        int const x = DAT_BuildingsState.buildings[buildingID].x;
        int const y = DAT_BuildingsState.buildings[buildingID].y;
        int const size = DAT_BuildingsState.buildings[buildingID].widthOrHeight;
        OpenSHC::Map::Buildings::BuildingTypeShort const type = DAT_BuildingsState.buildings[buildingID].buildingType;
        int const typeInt = type;
        int workerTile = DAT_TerrainDefinedData.orientationRelativeBuildingTileOffset1[size][rotation];
        int displayTile = DAT_TerrainDefinedData.orientationRelativeBuildingTileOffset2[size][rotation];
        int extraTile = -1;
        switch (typeInt) {
        case OpenSHC::Map::Buildings::BT_IRONMINE:
        case OpenSHC::Map::Buildings::BT_PITCHRIG:
        case OpenSHC::Map::Buildings::BT_HUNTERSHUT:
        case OpenSHC::Map::Buildings::BT_BLACKSMITH:
        case OpenSHC::Map::Buildings::BT_BREWERY:
        case OpenSHC::Map::Buildings::BT_OILSMELTER:
        case OpenSHC::Map::Buildings::BT_STABLES:
        case OpenSHC::Map::Buildings::BT_MANORHOUSE:
        case OpenSHC::Map::Buildings::BT_KEEPFOUR:
        case OpenSHC::Map::Buildings::BT_KEEPFIVE:
        case OpenSHC::Map::Buildings::BT_TUNNEL:
        case OpenSHC::Map::Buildings::BT_FIREBALLISTA:
        case OpenSHC::Map::Buildings::BT_MAYPOLE:
        case OpenSHC::Map::Buildings::BT_CATAPULT:
        case OpenSHC::Map::Buildings::BT_TREBUCHET:
        case OpenSHC::Map::Buildings::BT_SIEGE_TOWER:
        case OpenSHC::Map::Buildings::BT_BATTERING_RAM:
        case OpenSHC::Map::Buildings::BT_SHIELD:
        case OpenSHC::Map::Buildings::BT_TUNNEL_CONSTRUCTION:
            displayTile = workerTile;
            workerTile = DAT_TerrainDefinedData.orientationRelativeBuildingTileOffset2[size][rotation];
            break;
        case OpenSHC::Map::Buildings::BT_DRAWBRIDGE:
            workerTile = DAT_TerrainDefinedData.orientationRelativeBuildingTileOffset1[size][rotation];
            switch (rotation) {
            case 0:
                displayTile = 19;
                extraTile = 6;
                break;
            case 1:
                displayTile = 21;
                extraTile = 8;
                break;
            case 2:
                displayTile = 5;
                extraTile = 18;
                break;
            case 3:
                displayTile = 3;
                extraTile = 16;
            }
            break;
        case OpenSHC::Map::Buildings::BT_GALLOWS:
        case OpenSHC::Map::Buildings::BT_GIBBET:
            workerTile = -1;
        }

        if (size <= 2 && type != OpenSHC::Map::Buildings::BT_GIBBET && type != OpenSHC::Map::Buildings::BT_GALLOWS) {
            int const tile = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
            this->MiscDisplayLayer[tile] |= MD_BUILDING_MAIN_TILE;
            return;
        }

        int clearIndex = 0;
        do {
            this->getBuildingSizeIndexMappingData(clearIndex, size);
            int const tile
                = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + x + this->buildingX;
            this->MiscDisplayLayer[tile] &= ~MD_BUILDING_TILES;
            clearIndex++;
        } while (clearIndex < this->constructionTileCount);

        int index = 0;
        do {
            this->getBuildingSizeIndexMappingData(index, size);
            int const tile
                = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + x + this->buildingX;
            if (typeInt == OpenSHC::Map::Buildings::BT_GRANARY) {
                this->MiscDisplayLayer[tile] |= MD_BUILDING_OVERLAY_TILE;
            } else if (typeInt == OpenSHC::Map::Buildings::BT_ARMORY) {
                this->MiscDisplayLayer[tile] |= MD_BUILDING_OVERLAY_TILE;
            } else if (index == workerTile) {
                this->MiscDisplayLayer[tile] |= MD_BUILDING_OVERLAY_TILE;
                DAT_BuildingsState.buildings[buildingID].gmOverlayTile = tile;
            }
            if (index == displayTile) {
                this->MiscDisplayLayer[tile] |= MD_BUILDING_MAIN_TILE;
                DAT_BuildingsState.buildings[buildingID].miscDisplayLayerTile = tile;
            }
            if (index == extraTile) {
                this->MiscDisplayLayer[tile] |= MD_BUILDING_TILES;
                DAT_BuildingsState.buildings[buildingID].miscDisplayLayerTile = tile;
            }
            index++;
        } while (index < this->constructionTileCount);
    }

}
}
