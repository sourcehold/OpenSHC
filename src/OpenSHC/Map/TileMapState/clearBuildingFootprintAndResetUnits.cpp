#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/LogicHelpers/MiscDisplay.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_BUILDING;
    using OpenSHC::Map::LogicHelpers::L_CRENEL;
    using OpenSHC::Map::LogicHelpers::L_CRENEL_MERLON;
    using OpenSHC::Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
    using OpenSHC::Map::LogicHelpers::L_STAIRS;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;
    using OpenSHC::Map::LogicHelpers::MD_GATEHOUSE_RAISED;
    using OpenSHC::Map::LogicHelpers::MD_RUBBLE_EDGE;
    using OpenSHC::Map::LogicHelpers::MD_RUBBLE_INNER;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004FAEF0
    // FUNCTION: STRONGHOLDCRUSADER 0x004FAB70
    void TileMapState::clearBuildingFootprintAndResetUnits(int x, int y, int size)
    {
        int buildingSizeTileIndex = 0;

        do {
            this->getBuildingSizeIndexMappingData(buildingSizeTileIndex, size);
            int tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
            this->LogicLayer[tile]
                &= ~(L_WALL_OR_GATEHOUSE | L_CRENEL | L_BUILDING | L_STAIRS | L_CRENEL_MERLON | L_KEEP_NON_MANOR_HOUSE);
            if ((this->MiscDisplayLayer[tile] & MD_GATEHOUSE_RAISED) != 0) {
                this->MiscDisplayLayer[tile] &= ~MD_GATEHOUSE_RAISED;
                this->HeightLayer[tile] = this->DefaultHeightLayer[tile];
            }
            int buildingID = this->BuildingLayer[tile];
            this->BuildingLayer[tile] = 0;
            if (DAT_BuildingsState.buildings[buildingID].noRubble == 0) {
                this->BuildingWasLayer[tile] = 0;
            } else if (this->isFootprintIndexOnEdge(buildingSizeTileIndex, size)) {
                this->MiscDisplayLayer[tile] |= MD_RUBBLE_EDGE;
            } else {
                this->MiscDisplayLayer[tile] |= MD_RUBBLE_INNER;
            }
            for (int unitID = this->UnitLayer[tile]; unitID != 0;
                unitID = DAT_UnitsState.units[unitID].nextUnitOnTheSameTile) {
                DAT_UnitsState.units[unitID].vanish = 0;
                DAT_UnitsState.units[unitID].gatePassageCountdown = 0;
            }
            buildingSizeTileIndex++;
            this->ChangedLayer[tile] = 2;
        } while (buildingSizeTileIndex < this->constructionTileCount);
    }

}
}
