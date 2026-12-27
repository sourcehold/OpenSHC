#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/TileMapStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_BOULDERS;
    using OpenSHC::Map::LogicHelpers::L_BUILDING;
    using OpenSHC::Map::LogicHelpers::L_FORD;
    using OpenSHC::Map::LogicHelpers::L_IRON;
    using OpenSHC::Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
    using OpenSHC::Map::LogicHelpers::L_MARSH;
    using OpenSHC::Map::LogicHelpers::L_MOAT;
    using OpenSHC::Map::LogicHelpers::L_MOAT_DUG_OR_PLANNED;
    using OpenSHC::Map::LogicHelpers::L_PLAIN1_AND_FARM;
    using OpenSHC::Map::LogicHelpers::L_RIVER;
    using OpenSHC::Map::LogicHelpers::L_ROCKY;
    using OpenSHC::Map::LogicHelpers::L_SEA;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00502870
    // FUNCTION: STRONGHOLDCRUSADER 0x005024F0
    BOOLEnum TileMapState::isValidCastleSiteLocation(int x, int y, MappersEnum commandBuildingType)
    {
        int tile = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
        int const baseTile = tile;
        int const baseY = y;
        int validTiles = 0;

        int enemyRange;
        int searchRange;
        if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
            enemyRange = PLED_UNIT_MULTIPLAYER;
            searchRange = PLED_BUILDING_MULTIPLAYER;
        } else {
            enemyRange = PLED_UNIT_SOLITARY;
            searchRange = PLED_BUILDING_SOLITARY;
        }

        for (int index = 0; index < 9; index++) {
            this->getTileForBrush(0, index, &tile, &y, baseTile, baseY);
            int const brushTile = tile;
            if (this->OrganismLayer[brushTile] != 0) {
                continue;
            }
            if ((this->LogicLayer[brushTile] & (L_BUILDING | L_KEEP_NON_MANOR_HOUSE)) != 0) {
                continue;
            }
            if (this->BuildingLayer[brushTile] != 0) {
                continue;
            }
            if ((this->LogicLayer[brushTile] & (L_WALL_OR_GATEHOUSE | L_BOULDERS | L_IRON | L_RIVER | L_FORD | L_MARSH))
                != 0) {
                continue;
            }
            if ((this->LogicLayer[brushTile] & (L_SEA | L_PLAIN1_AND_FARM | L_ROCKY)) != 0) {
                continue;
            }

            int const brushY = y;
            int const tileX = brushTile - DAT_ViewportRenderState.translationMatrix[brushY].addXgetTile;
            if (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_EDITOR
                && DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SIEGE_THAT
                && DAT_PathFindingState.isEnemyUnitWithinDistance(
                    DAT_GameSynchronyState.currentPlayerSlotID, tileX, brushY, enemyRange)) {
                continue;
            }
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                int const buildRange = this->getCastleBuildRangeForMapSize();
                if (DAT_PathFindingState.isOpponentBuildingInRange(DAT_GameSynchronyState.currentPlayerSlotID, tileX,
                        brushY, searchRange, -1, -1, buildRange + CBRG_OPPONENT_MARGIN)) {
                    continue;
                }
            }

            if (commandBuildingType == OpenSHC::Map::M_MAPPER_MOAT) {
                if ((this->LogicLayer[brushTile] & (L_MOAT | L_MOAT_DUG_OR_PLANNED)) == 0) {
                    validTiles += 1;
                }
            } else if (commandBuildingType != OpenSHC::Map::M_MAPPER_ANTIMOAT
                || (this->LogicLayer[brushTile] & L_MOAT_DUG_OR_PLANNED) != 0) {
                validTiles += 1;
            }
        }
        if (validTiles != 0) {
            return TRUE;
        }
        return FALSE;
    }

}
}
