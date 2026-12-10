#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/UI/BottomLeftTextDisplayState.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Map/LogicHelpers/WallOwner.hpp"

#include "OpenSHC/Globals/DAT_BottomLeftTextDisplayState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_BUILDING;
    using OpenSHC::Map::LogicHelpers::L_STOCKPILEUnk;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;
    using OpenSHC::Map::LogicHelpers::WO_OWNER_MASK;

    // FUNCTION: STRONGHOLDCRUSADER 0x00508540
    void TileMapState::placeStockpile(int playerID, uint x, uint y, BuildingTypeShort buildingType, uint buildingSize,
        int variation, int averageHeight)
    {
        int const uid = DAT_GameCore::instance.uniqueGameObjectTracker;

        int buildingID;
        for (int part = 0; part < countof(DAT_TerrainDefinedData::instance.Stockpile_BuildingPartsOffsets); part++) {
            buildingID = MACRO_CALL_MEMBER(
                OpenSHC::Map::Buildings::BuildingsState_Func::setupBuildingData, DAT_BuildingsState::ptr)(playerID,
                DAT_TerrainDefinedData::instance.Stockpile_BuildingPartsOffsets[part].x + x,
                DAT_TerrainDefinedData::instance.Stockpile_BuildingPartsOffsets[part].y + y, averageHeight + 10,
                (BuildingType)buildingType, 2, playerID, variation);
            DAT_BuildingsState::instance.buildings[buildingID].uidWhenPlaced = uid;
            DAT_BuildingsState::instance.buildings[buildingID].field_0x190 = part + 1;
            int index = 0;
            do {
                MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::getBuildingSizeIndexMappingData, this)(index, 2);
                int const tile
                    = DAT_ViewportRenderState::instance
                          .translationMatrix[DAT_TerrainDefinedData::instance.Stockpile_BuildingPartsOffsets[part].y
                              + this->buildingY + y]
                          .addXgetTile
                    + DAT_TerrainDefinedData::instance.Stockpile_BuildingPartsOffsets[part].x + x + this->buildingX;
                this->HeightLayer[tile] = averageHeight + 10;
                this->LogicLayer[tile] |= L_STOCKPILEUnk | L_WALL_OR_GATEHOUSE | L_BUILDING;
                this->WallOwnerLayer[tile] = this->WallOwnerLayer[tile] & ~WO_OWNER_MASK | (playerID - 1);
                this->BuildingLayer[tile] = buildingID;
                this->BuildingWasLayer[tile] = buildingType;
                this->ChangedLayer[tile] = 2;
                index++;
            } while (index < this->constructionTileCount);
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::updatePathLinkagesForBuilding, this)(buildingID);
        }

        this->placedBuildingID = buildingID;
        // count > slot: the usual bound forms change how this loop is unrolled or ended
        for (int slot = 0; countof(DAT_TerrainDefinedData::instance.StockpilePathableOffsets) > slot; slot++) {
            // through a reference: indexed directly, the offsets are added in a different order
            Navigation::Algorithms::XYPair const& offset
                = DAT_TerrainDefinedData::instance.StockpilePathableOffsets[slot];
            int const tile
                = DAT_ViewportRenderState::instance.translationMatrix[offset.y + y].addXgetTile + offset.x + x;
            this->LogicLayer[tile] |= L_STOCKPILEUnk | L_WALL_OR_GATEHOUSE;
            this->HeightLayer[tile] = averageHeight + 10;
            this->AlphaGFXLayer[tile] = buildingID;
            this->BuildingWasLayer[tile] = buildingType;
            this->WallOwnerLayer[tile] &= ~WO_OWNER_MASK;
            this->WallOwnerLayer[tile] |= playerID - 1;
            this->ChangedLayer[tile] = 2;
        }

        if (playerID == DAT_GameSynchronyState::instance.currentPlayerSlotID
            && DAT_BuildingsState::instance.buildings[buildingID].buildingTypeBasedEmployeeCount
                > DAT_GameState::instance.playerDataArray[playerID].availablePeasantsAtFire
            && (DAT_GameState::instance.playerDataArray[playerID].populationCap
                    <= DAT_GameState::instance.playerDataArray[playerID].currentPopulation
                || DAT_GameState::instance.playerDataArray[playerID].popularity < 5000)) {
            MACRO_CALL_MEMBER(OpenSHC::UI::BottomLeftTextDisplayState_Func::setBottomLeftTextDisplayText,
                DAT_BottomLeftTextDisplayState::ptr)(1, OpenSHC::DE::SHCDE::TEXT_PANEL_FEEDBACK, 1, 0, 100, 6000);
        }
    }

}
}
