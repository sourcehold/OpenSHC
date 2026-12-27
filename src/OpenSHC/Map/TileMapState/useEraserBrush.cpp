#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00501B40
    // FUNCTION: STRONGHOLDCRUSADER 0x005017C0
    void TileMapState::useEraserBrush(int x, int y, int brush)
    {
        int const brushSize = DAT_TerrainDefinedData.BrushSizeArray[brush];
        int const baseTile = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
        int const baseY = y;
        int tile = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
        DAT_EntityState.destroyEntitiesOnTile(tile);

        for (int index = 0; index < brushSize; index++) {
            this->getTileForBrush(TRUE, index, &tile, &y, baseTile, baseY);
            int const organism = this->OrganismLayer[tile];
            if (organism != 0) {
                if (organism >= countof(DAT_LandscapeState.trees)) {
                    DAT_LandscapeState.removeRock(organism - countof(DAT_LandscapeState.trees));
                    DAT_PathFindingState.updateWalkAndPathLayer(8, x, y);
                } else {
                    DAT_LandscapeState.removeTree(organism);
                    DAT_PathFindingState.updateWalkAndPathLayer(3, x, y);
                }
                DAT_PathFindingState.toggleUpdateSeparateAreaTileMap = 1;
            }
        }

        y = baseY;
        for (int index = 0; index < brushSize; index++) {
            this->getTileForBrush(TRUE, index, &tile, &y, baseTile, baseY);
            int const brushY = y;
            this->placementOnWall = 0;
            this->validateBuildingPlacementAtTile(0, x, brushY);
            if (this->buildingPlacementFail != FALSE) {
                continue;
            }
            if (this->placementOnWall == 0) {
                int const targetID = this->cursorTargetID;
                if (targetID == -1) {
                    continue;
                }
                int const owner = DAT_BuildingsState.buildings[targetID].owner;
                if (targetID
                        == DAT_GameState.playerDataArray[owner]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                            .id
                    && DAT_GameState.playerDataArray[owner]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_STOCKPILE]
                            .id
                        != 0) {
                    this->showNoRubbleWhenDestroyingBuilding = 1;
                    DAT_BuildingsState.destroyBuildingAndLinkedDuplicates(DAT_GameState.playerDataArray[owner]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_STOCKPILE]
                            .id);
                }
                if (DAT_BuildingsState.buildings[targetID].buildingType == OpenSHC::Map::Buildings::BT_STOCKPILE
                    && DAT_GameState.playerDataArray[owner]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                            .id
                        != 0) {
                    this->showNoRubbleWhenDestroyingBuilding = 1;
                    DAT_BuildingsState.destroyBuildingAndLinkedDuplicates(DAT_GameState.playerDataArray[owner]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                            .id);
                }
                this->showNoRubbleWhenDestroyingBuilding = 1;
                DAT_BuildingsState.destroyBuildingAndLinkedDuplicates(this->cursorTargetID);
            } else {
                this->spawnEraserTileEffect(0, DAT_ViewportRenderState.translationMatrix[brushY].addXgetTile + x);
            }
        }

        y = baseY;
        for (int index = 0; index < brushSize; index++) {
            this->getTileForBrush(TRUE, index, &tile, &y, baseTile, baseY);
            for (int unit = DAT_TileMapState.UnitLayer[tile]; unit != 0;
                unit = DAT_UnitsState.units[unit].nextUnitOnTheSameTile) {
                DAT_UnitsState.units[unit].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            }
        }
    }

}
}
