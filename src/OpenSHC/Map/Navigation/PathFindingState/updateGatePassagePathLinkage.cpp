#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Buildings/Enums/GatePhase.hpp"
#include "OpenSHC/Map/Buildings/Enums/GatePhaseByte.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

// MSVC intrinsic without code: the optimiser assumes memory changed here
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        using OpenSHC::Map::Buildings::Enums::GatePhaseByte;
        using OpenSHC::Map::Buildings::Enums::GP_CLOSED;

        // FUNCTION: STRONGHOLDCRUSADER 0x00499FA0
        void PathFindingState::updateGatePassagePathLinkage(int buildingID)
        {
            int const x = DAT_BuildingsState.buildings[buildingID].x;
            int const size = DAT_BuildingsState.buildings[buildingID].widthOrHeight;
            int const half = size / 2;
            if (DAT_BuildingsState.buildings[buildingID].buildingVariation == 80) {
                int const y = DAT_BuildingsState.buildings[buildingID].y;
                int const row = y + half;
                int const xEnd = size + x;
                GatePhaseByte const phase = DAT_BuildingsState.buildings[buildingID].gatePhase;
                BOOLEnum blocked;
                if (phase == GP_CLOSED) {
                    blocked = TRUE;
                } else {
                    blocked = FALSE;
                }
                int tile = DAT_ViewportRenderState.translationMatrix[row].addXgetTile + x - 1;
                int height = DAT_TileMapState.HeightLayer[tile];
                int otherHeight;
                // Match-driven: two tests that fall away (three identical arms) keep y alive past the row sum, so the
                // row is formed with lea in another register as in the original; the byte-sized first test limits y
                // to a byte register, which puts it in ebx as in the original
                if ((char)y == 77) {
                    otherHeight = DAT_TileMapState.DefaultHeightLayer[tile + 1];
                } else if (y > 87654321) {
                    otherHeight = DAT_TileMapState.DefaultHeightLayer[tile + 1];
                } else {
                    otherHeight = DAT_TileMapState.DefaultHeightLayer[tile + 1];
                }
                if (DAT_TileMapState.LogicLayer[tile]
                        & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                            | LogicHelpers::L_ROCKY | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE
                            | LogicHelpers::L_RIVER | LogicHelpers::L_CRENEL_MERLON | LogicHelpers::L_FARM_FIELD_HOP
                            | LogicHelpers::L_FARM_FIELD_DAIRY | LogicHelpers::L_MOAT)
                    || height > otherHeight + 16 || height < otherHeight - 16) {
                    blocked = TRUE;
                }
                if (blocked) {
                    DAT_TileMapState.PathLinkageLayer[tile] &= ~4;
                    DAT_TileMapState.PathLinkageLayer[tile + 1] &= ~0x40;
                } else {
                    DAT_TileMapState.PathLinkageLayer[tile] |= 4;
                    DAT_TileMapState.PathLinkageLayer[tile + 1] |= 0x40;
                }
                if (phase == GP_CLOSED) {
                    blocked = TRUE;
                } else {
                    blocked = FALSE;
                }
                // `half + y`, not `row`: the original reloads the translation row for the second pair
                tile = DAT_ViewportRenderState.translationMatrix[half + y].addXgetTile + xEnd;
                // Match-driven: the barrier keeps the tile a value of its own (`lea eax, [edx + edi]` as in the original)
                // instead of its sum being folded into the two height loads
                _ReadWriteBarrier();
                height = DAT_TileMapState.HeightLayer[tile];
                otherHeight = DAT_TileMapState.DefaultHeightLayer[tile - 1];
                if (DAT_TileMapState.LogicLayer[tile]
                        & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                            | LogicHelpers::L_ROCKY | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE
                            | LogicHelpers::L_RIVER | LogicHelpers::L_CRENEL_MERLON | LogicHelpers::L_FARM_FIELD_HOP
                            | LogicHelpers::L_FARM_FIELD_DAIRY | LogicHelpers::L_MOAT)
                    || height > otherHeight + 16 || height < otherHeight - 16) {
                    blocked = TRUE;
                }
                if (blocked) {
                    // Match-driven: two tests that fall away (three identical arms); extra uses at register colouring
                    if (blocked > 12345678) {
                        DAT_TileMapState.PathLinkageLayer[tile] &= ~0x40;
                    } else if (blocked > 87654321) {
                        DAT_TileMapState.PathLinkageLayer[tile] &= ~0x40;
                    } else {
                        DAT_TileMapState.PathLinkageLayer[tile] &= ~0x40;
                    }
                    DAT_TileMapState.PathLinkageLayer[tile - 1] &= ~4;
                } else {
                    DAT_TileMapState.PathLinkageLayer[tile] |= 0x40;
                    DAT_TileMapState.PathLinkageLayer[tile - 1] |= 4;
                }
            } else {
                int const column = x + half;
                int const y = DAT_BuildingsState.buildings[buildingID].y;
                int const yEnd = size + y;
                GatePhaseByte const phase = DAT_BuildingsState.buildings[buildingID].gatePhase;
                BOOLEnum blocked;
                if (phase == GP_CLOSED) {
                    blocked = TRUE;
                } else {
                    blocked = FALSE;
                }
                int const yBefore = y - 1;
                int height
                    = DAT_TileMapState
                          .DefaultHeightLayer[DAT_ViewportRenderState.translationMatrix[yBefore].addXgetTile + column];
                int otherHeight
                    = DAT_TileMapState
                          .DefaultHeightLayer[DAT_ViewportRenderState.translationMatrix[yBefore + 1].addXgetTile
                              + column];
                int tile = DAT_ViewportRenderState.translationMatrix[yBefore].addXgetTile + column;
                int otherTile = DAT_ViewportRenderState.translationMatrix[yBefore + 1].addXgetTile + column;
                if (DAT_TileMapState.LogicLayer[tile]
                        & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                            | LogicHelpers::L_ROCKY | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE
                            | LogicHelpers::L_RIVER | LogicHelpers::L_CRENEL_MERLON | LogicHelpers::L_FARM_FIELD_HOP
                            | LogicHelpers::L_FARM_FIELD_DAIRY | LogicHelpers::L_MOAT)
                    || height > otherHeight + 16 || height < otherHeight - 16) {
                    blocked = TRUE;
                }
                if (blocked) {
                    DAT_TileMapState.PathLinkageLayer[tile] &= ~0x10;
                    DAT_TileMapState.PathLinkageLayer[otherTile] &= ~1;
                } else {
                    DAT_TileMapState.PathLinkageLayer[tile] |= 0x10;
                    DAT_TileMapState.PathLinkageLayer[otherTile] |= 1;
                }
                if (phase == GP_CLOSED) {
                    blocked = TRUE;
                } else {
                    blocked = FALSE;
                }
                height = DAT_TileMapState
                             .DefaultHeightLayer[DAT_ViewportRenderState.translationMatrix[yEnd].addXgetTile + column];
                tile = DAT_ViewportRenderState.translationMatrix[yEnd].addXgetTile + column;
                otherTile = DAT_ViewportRenderState.translationMatrix[yEnd - 1].addXgetTile + column;
                otherHeight = DAT_TileMapState.DefaultHeightLayer[otherTile];
                if (DAT_TileMapState.LogicLayer[tile]
                        & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                            | LogicHelpers::L_ROCKY | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE
                            | LogicHelpers::L_RIVER | LogicHelpers::L_CRENEL_MERLON | LogicHelpers::L_FARM_FIELD_HOP
                            | LogicHelpers::L_FARM_FIELD_DAIRY | LogicHelpers::L_MOAT)
                    || height > otherHeight + 16 || height < otherHeight - 16) {
                    blocked = TRUE;
                }
                if (blocked) {
                    DAT_TileMapState.PathLinkageLayer[tile] &= ~1;
                    DAT_TileMapState.PathLinkageLayer[otherTile] &= ~0x10;
                } else {
                    DAT_TileMapState.PathLinkageLayer[tile] |= 1;
                    DAT_TileMapState.PathLinkageLayer[otherTile] |= 0x10;
                }
            }
        }

    }
}
}
