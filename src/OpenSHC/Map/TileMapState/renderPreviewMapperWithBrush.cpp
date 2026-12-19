#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/TileMapStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Game::GameMode;
    using OpenSHC::Game::GameMode2;

    // FUNCTION: STRONGHOLDCRUSADER 0x00508A00
    void TileMapState::renderPreviewMapperWithBrush(uint x, uint y, MappersEnum mapper)
    {
        if (!DAT_ViewportRenderState.xyAreValid(x, y)) {
            return;
        }

        int brushSize = DAT_TerrainDefinedData.BrushSizeArray[this->editorActiveBrush];
        int const baseTile = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
        this->buildingPlacementFail = FALSE;
        if (mapper == OpenSHC::Map::M_MAPPER_POND1 || mapper == OpenSHC::Map::M_MAPPER_POND2_SMALL
            || mapper == OpenSHC::Map::M_MAPPER_POND3_LARGE1 || mapper == OpenSHC::Map::M_MAPPER_POND4_LARGE2) {
            return;
        }
        this->buildingPlacementFail = TRUE;
        if (mapper == OpenSHC::Map::M_MAPPER_SIGNPOST) {
            return;
        }

        ushort gfx;
        switch (mapper) {
        case OpenSHC::Map::M_MAPPER_SEA:
        case OpenSHC::Map::M_MAPPER_SHALLOWS:
        case OpenSHC::Map::M_MAPPER_RIVER:
        case OpenSHC::Map::M_MAPPER_MARSH:
        case OpenSHC::Map::M_MAPPER_DUGMOAT:
        case OpenSHC::Map::M_MAPPER_MOAT:
            gfx = 57;
            break;
        case OpenSHC::Map::M_MAPPER_BEACH:
        case OpenSHC::Map::M_MAPPER_FORD:
            gfx = 58;
            break;
        case OpenSHC::Map::M_MAPPER_ROCKY:
        case OpenSHC::Map::M_MAPPER_STONES:
        case OpenSHC::Map::M_MAPPER_BOULDERS:
        case OpenSHC::Map::M_MAPPER_PEBBLES:
        case OpenSHC::Map::M_MAPPER_IRON:
            gfx = 59;
            break;
        case OpenSHC::Map::M_MAPPER_UNDUGMOAT:
        case OpenSHC::Map::M_MAPPER_OIL:
            gfx = 61;
            break;
        case OpenSHC::Map::M_MAPPER_TREE_OLIVE:
        case OpenSHC::Map::M_MAPPER_TREE_DATE:
        case OpenSHC::Map::M_MAPPER_TREE_COCONUT:
        case OpenSHC::Map::M_MAPPER_TREE_CHERRY:
        case OpenSHC::Map::M_MAPPER_SHRUB_NEEDLE_PALM_A:
        case OpenSHC::Map::M_MAPPER_SHRUB_NEEDLE_PALM_B:
        case OpenSHC::Map::M_MAPPER_SHRUB_NEEDLE_PALM_C:
        case OpenSHC::Map::M_MAPPER_SHRUB_NEEDLE_PALM_D:
        case OpenSHC::Map::M_MAPPER_SHRUB_NEEDLE_PALM_E:
        case OpenSHC::Map::M_MAPPER_SHRUB_PYGMY_A:
        case OpenSHC::Map::M_MAPPER_SHRUB_PYGMY_B:
        case OpenSHC::Map::M_MAPPER_SHRUB_PYGMY_C:
        case OpenSHC::Map::M_MAPPER_SHRUB_PYGMY_D:
        case OpenSHC::Map::M_MAPPER_SHRUB_PYGMY_E:
        case OpenSHC::Map::M_MAPPER_SHRUB_PIPE_CACTUS:
        case OpenSHC::Map::M_MAPPER_SHRUB_SUCCULENT:
        case OpenSHC::Map::M_MAPPER_SHRUB_CYCAD:
        case OpenSHC::Map::M_MAPPER_SHRUB_PRICKLYPEAR:
        case OpenSHC::Map::M_MAPPER_DEER:
        case OpenSHC::Map::M_MAPPER_LION:
        case OpenSHC::Map::M_MAPPER_RABBIT:
        case OpenSHC::Map::M_MAPPER_CAMEL:
        case OpenSHC::Map::M_MAPPER_CROW_SEAGULL:
        case OpenSHC::Map::M_MAPPER_SEAGULL:
            brushSize = 1;
        case OpenSHC::Map::M_MAPPER_RAISE:
        case OpenSHC::Map::M_MAPPER_LOWER:
        case OpenSHC::Map::M_MAPPER_EQUALISE:
        case OpenSHC::Map::M_MAPPER_MOUNTAIN:
        case OpenSHC::Map::M_MAPPER_HILL:
        case OpenSHC::Map::M_MAPPER_DELETE:
            gfx = 62;
            break;
        case OpenSHC::Map::M_MAPPER_SCRUB:
        case OpenSHC::Map::M_MAPPER_DIRT:
        case OpenSHC::Map::M_MAPPER_DUNES:
            gfx = 60;
            break;
        default:
            gfx = 56;
        }

        switch (mapper) {
        case OpenSHC::Map::M_MAPPER_UNDUGMOAT:
        case OpenSHC::Map::M_MAPPER_DUGMOAT:
        case OpenSHC::Map::M_MAPPER_MOAT:
        case OpenSHC::Map::M_MAPPER_ANTIMOAT:
            if (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_EDITOR
                && DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SIEGE_THAT) {
                int enemyRange;
                int searchRange;
                if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                    enemyRange = PLED_UNIT_MULTIPLAYER;
                    searchRange = PLED_BUILDING_MULTIPLAYER;
                } else {
                    enemyRange = PLED_UNIT_SOLITARY;
                    searchRange = PLED_BUILDING_SOLITARY;
                }
                if (DAT_PathFindingState.isEnemyUnitWithinDistance(
                        DAT_GameSynchronyState.currentPlayerSlotID, x, y, enemyRange)
                    != FALSE) {
                    gfx = 62;
                }
                if (DAT_PathFindingState.isSignPostWithinDistance(
                        x, y, DAT_GameState.mapAndTime.signpostNoBuildDistance + SNBD_PLACEMENT_MARGIN)
                    != FALSE) {
                    gfx = 62;
                }
                if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                    int const buildRange = this->getCastleBuildRangeForMapSize();
                    if (DAT_PathFindingState.isOpponentBuildingInRange(DAT_GameSynchronyState.currentPlayerSlotID, x, y,
                            searchRange, -1, -1, buildRange + CBRG_OPPONENT_MARGIN)
                        != 0) {
                        gfx = 62;
                    }
                }
            }
        }

        uint const tileX = *(uint volatile*)&x;
        x = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + tileX;
        {
            int brushY;
            if (mapper != OpenSHC::Map::M_MAPPER_DUGMOAT && mapper != OpenSHC::Map::M_MAPPER_UNDUGMOAT
                && mapper != OpenSHC::Map::M_MAPPER_MOAT && mapper != OpenSHC::Map::M_MAPPER_ANTIMOAT) {
                brushY = y;
                for (int index = 0; index < brushSize; index++) {
                    this->getTileForBrush(TRUE, index, (int*)&x, &brushY, baseTile, y);
                    this->ConstructionGFXLayer[x] = gfx;
                }
            } else {
                int index = 0;
                brushY = y;
                for (; index < 9; index++) {
                    this->getTileForBrush(FALSE, index, (int*)&x, &brushY, baseTile, y);
                    this->ConstructionGFXLayer[x] = gfx;
                }
            }
        }
    }

}
}
