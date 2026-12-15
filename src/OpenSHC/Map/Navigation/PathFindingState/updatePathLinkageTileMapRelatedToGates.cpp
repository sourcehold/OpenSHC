#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Buildings/Enums/GatePhase.hpp"
#include "OpenSHC/Map/Buildings/Enums/GatePhaseByte.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        using OpenSHC::Map::Buildings::Enums::GatePhaseByte;
        using OpenSHC::Map::Buildings::Enums::GP_CLOSED;

        // FUNCTION: STRONGHOLDCRUSADER 0x00499FA0
        void PathFindingState::updatePathLinkageTileMapRelatedToGates(int buildingID)
        {
            int const x = DAT_BuildingsState::instance.buildings[buildingID].x;
            int const size = DAT_BuildingsState::instance.buildings[buildingID].widthOrHeight;
            int const half = size / 2;
            if (DAT_BuildingsState::instance.buildings[buildingID].buildingVariation == 80) {
                int const row = DAT_BuildingsState::instance.buildings[buildingID].y + half;
                int const xEnd = size + x;
                GatePhaseByte const phase = DAT_BuildingsState::instance.buildings[buildingID].gatePhase;
                BOOLEnum blocked;
                if (phase == GP_CLOSED) {
                    blocked = TRUE;
                } else {
                    blocked = FALSE;
                }
                int tile = DAT_ViewportRenderState::instance.translationMatrix[row].addXgetTile + x - 1;
                int height = DAT_TileMapState::instance.HeightLayer[tile];
                int otherHeight = DAT_TileMapState::instance.DefaultHeightLayer[tile + 1];
                if (DAT_TileMapState::instance.LogicLayer[tile]
                        & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                            | LogicHelpers::L_ROCKY | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE
                            | LogicHelpers::L_RIVER | LogicHelpers::L_CRENEL_VARIATIONUnk
                            | LogicHelpers::L_FARM_FIELD_HOP | LogicHelpers::L_FARM_FIELD_DAIRY | LogicHelpers::L_MOAT)
                    || height > otherHeight + 16 || height < otherHeight - 16) {
                    blocked = TRUE;
                }
                if (blocked) {
                    DAT_TileMapState::instance.PathLinkageLayer[tile] &= ~4;
                    DAT_TileMapState::instance.PathLinkageLayer[tile + 1] &= ~0x40;
                } else {
                    DAT_TileMapState::instance.PathLinkageLayer[tile] |= 4;
                    DAT_TileMapState::instance.PathLinkageLayer[tile + 1] |= 0x40;
                }
                if (phase == GP_CLOSED) {
                    blocked = TRUE;
                } else {
                    blocked = FALSE;
                }
                tile = DAT_ViewportRenderState::instance.translationMatrix[row].addXgetTile + xEnd;
                height = DAT_TileMapState::instance.HeightLayer[tile];
                otherHeight = DAT_TileMapState::instance.DefaultHeightLayer[tile - 1];
                if (DAT_TileMapState::instance.LogicLayer[tile]
                        & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                            | LogicHelpers::L_ROCKY | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE
                            | LogicHelpers::L_RIVER | LogicHelpers::L_CRENEL_VARIATIONUnk
                            | LogicHelpers::L_FARM_FIELD_HOP | LogicHelpers::L_FARM_FIELD_DAIRY | LogicHelpers::L_MOAT)
                    || height > otherHeight + 16 || height < otherHeight - 16) {
                    blocked = TRUE;
                }
                if (blocked) {
                    DAT_TileMapState::instance.PathLinkageLayer[tile] &= ~0x40;
                    DAT_TileMapState::instance.PathLinkageLayer[tile - 1] &= ~4;
                } else {
                    DAT_TileMapState::instance.PathLinkageLayer[tile] |= 0x40;
                    DAT_TileMapState::instance.PathLinkageLayer[tile - 1] |= 4;
                }
            } else {
                int const column = x + half;
                int const y = DAT_BuildingsState::instance.buildings[buildingID].y;
                int const yEnd = size + y;
                GatePhaseByte const phase = DAT_BuildingsState::instance.buildings[buildingID].gatePhase;
                BOOLEnum blocked;
                if (phase == GP_CLOSED) {
                    blocked = TRUE;
                } else {
                    blocked = FALSE;
                }
                int const yBefore = y - 1;
                int height
                    = DAT_TileMapState::instance
                          .DefaultHeightLayer[DAT_ViewportRenderState::instance.translationMatrix[yBefore].addXgetTile
                              + column];
                int otherHeight
                    = DAT_TileMapState::instance.DefaultHeightLayer
                          [DAT_ViewportRenderState::instance.translationMatrix[yBefore + 1].addXgetTile + column];
                int tile = DAT_ViewportRenderState::instance.translationMatrix[yBefore].addXgetTile + column;
                int otherTile = DAT_ViewportRenderState::instance.translationMatrix[yBefore + 1].addXgetTile + column;
                if (DAT_TileMapState::instance.LogicLayer[tile]
                        & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                            | LogicHelpers::L_ROCKY | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE
                            | LogicHelpers::L_RIVER | LogicHelpers::L_CRENEL_VARIATIONUnk
                            | LogicHelpers::L_FARM_FIELD_HOP | LogicHelpers::L_FARM_FIELD_DAIRY | LogicHelpers::L_MOAT)
                    || height > otherHeight + 16 || height < otherHeight - 16) {
                    blocked = TRUE;
                }
                if (blocked) {
                    DAT_TileMapState::instance.PathLinkageLayer[tile] &= ~0x10;
                    DAT_TileMapState::instance.PathLinkageLayer[otherTile] &= ~1;
                } else {
                    DAT_TileMapState::instance.PathLinkageLayer[tile] |= 0x10;
                    DAT_TileMapState::instance.PathLinkageLayer[otherTile] |= 1;
                }
                if (phase == GP_CLOSED) {
                    blocked = TRUE;
                } else {
                    blocked = FALSE;
                }
                height = DAT_TileMapState::instance
                             .DefaultHeightLayer[DAT_ViewportRenderState::instance.translationMatrix[yEnd].addXgetTile
                                 + column];
                tile = DAT_ViewportRenderState::instance.translationMatrix[yEnd].addXgetTile + column;
                otherTile = DAT_ViewportRenderState::instance.translationMatrix[yEnd - 1].addXgetTile + column;
                otherHeight = DAT_TileMapState::instance.DefaultHeightLayer[otherTile];
                if (DAT_TileMapState::instance.LogicLayer[tile]
                        & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                            | LogicHelpers::L_ROCKY | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE
                            | LogicHelpers::L_RIVER | LogicHelpers::L_CRENEL_VARIATIONUnk
                            | LogicHelpers::L_FARM_FIELD_HOP | LogicHelpers::L_FARM_FIELD_DAIRY | LogicHelpers::L_MOAT)
                    || height > otherHeight + 16 || height < otherHeight - 16) {
                    blocked = TRUE;
                }
                if (blocked) {
                    DAT_TileMapState::instance.PathLinkageLayer[tile] &= ~1;
                    DAT_TileMapState::instance.PathLinkageLayer[otherTile] &= ~0x10;
                } else {
                    DAT_TileMapState::instance.PathLinkageLayer[tile] |= 1;
                    DAT_TileMapState::instance.PathLinkageLayer[otherTile] |= 0x10;
                }
            }
        }

    }
}
}
