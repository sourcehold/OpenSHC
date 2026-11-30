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

    // FUNCTION: STRONGHOLDCRUSADER 0x005017C0
    void TileMapState::useEraserBrush(uint x, int y, int brush)
    {
        int const brushSize = DAT_TerrainDefinedData::instance.BrushSizeArray[brush];
        int const baseTile = DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + x;
        int const baseY = y;
        int tile = DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + x;
        MACRO_CALL_MEMBER(OpenSHC::Map::Entities::EntityState_Func::destroyEntitiesOnTile, DAT_EntityState::ptr)(tile);

        for (int index = 0; index < brushSize; index++) {
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::getTileForBrush, this)(
                TRUE, index, &tile, &y, baseTile, baseY);
            int const organism = this->OrganismLayer[tile];
            if (organism != 0) {
                if (organism >= countof(DAT_LandscapeState::instance.trees)) {
                    MACRO_CALL_MEMBER(OpenSHC::Map::LandscapeState_Func::removeRock, DAT_LandscapeState::ptr)(
                        organism - countof(DAT_LandscapeState::instance.trees));
                    MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::updateWalkAndPathLayer,
                        DAT_PathFindingState::ptr)(8, x, y);
                } else {
                    MACRO_CALL_MEMBER(OpenSHC::Map::LandscapeState_Func::removeTree, DAT_LandscapeState::ptr)(organism);
                    MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::updateWalkAndPathLayer,
                        DAT_PathFindingState::ptr)(3, x, y);
                }
                DAT_PathFindingState::instance.toggleUpdateSeparateAreaTileMap = 1;
            }
        }

        y = baseY;
        for (int index = 0; index < brushSize; index++) {
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::getTileForBrush, this)(
                TRUE, index, &tile, &y, baseTile, baseY);
            int const brushY = *(int volatile*)&y;
            this->placementOnWall = 0;
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::validateBuildingPlacementAtTile, this)(0, x, brushY);
            if (this->buildingPlacementFail != FALSE) {
                continue;
            }
            if (this->placementOnWall == 0) {
                int const targetID = this->cursorTargetID;
                if (targetID == -1) {
                    continue;
                }
                int const owner = DAT_BuildingsState::instance.buildings[targetID].owner;
                if (targetID
                        == DAT_GameState::instance.playerDataArray[owner]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                            .id
                    && DAT_GameState::instance.playerDataArray[owner]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_STOCKPILE]
                            .id
                        != 0) {
                    this->showNoRubbleWhenDestroyingBuilding = 1;
                    MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::destroyBuildingAndLinkedDuplicates,
                        DAT_BuildingsState::ptr)(DAT_GameState::instance.playerDataArray[owner]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_STOCKPILE]
                            .id);
                }
                if (DAT_BuildingsState::instance.buildings[targetID].buildingType
                        == OpenSHC::Map::Buildings::BT_STOCKPILE
                    && DAT_GameState::instance.playerDataArray[owner]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                            .id
                        != 0) {
                    this->showNoRubbleWhenDestroyingBuilding = 1;
                    MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::destroyBuildingAndLinkedDuplicates,
                        DAT_BuildingsState::ptr)(DAT_GameState::instance.playerDataArray[owner]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                            .id);
                }
                this->showNoRubbleWhenDestroyingBuilding = 1;
                MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::destroyBuildingAndLinkedDuplicates,
                    DAT_BuildingsState::ptr)(this->cursorTargetID);
            } else {
                MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::spawnEraserTileEffect, this)(
                    0, DAT_ViewportRenderState::instance.translationMatrix[brushY].addXgetTile + x);
            }
        }

        y = baseY;
        for (int index = 0; index < brushSize; index++) {
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::getTileForBrush, this)(
                TRUE, index, &tile, &y, baseTile, baseY);
            for (int unit = DAT_TileMapState::instance.UnitLayer[tile]; unit != 0;
                unit = DAT_UnitsState::instance.units[unit].nextUnitOnTheSameTile) {
                DAT_UnitsState::instance.units[unit].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            }
        }
    }

}
}
