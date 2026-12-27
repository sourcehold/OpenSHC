#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"

#include "OpenSHC/Globals/DAT_ClimbLogicDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

// The CRT's absolute symbol __except_list has the value 0. Its address is a constant the optimiser cannot fold
// but the linker can: `(int)&absoluteZero + 3` is the immediate 3 in the image. See the function below. The name is
// an alias, which the linker resolves after the libraries: a direct reference makes it take the CRT's exsup.obj, which
// defines __except_list, before wincrt0.obj, where the original has it much later.
extern "C" char absoluteZero;
#pragma comment(linker, "/alternatename:_absoluteZero=__except_list")

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using namespace OpenSHC::Map::LogicHelpers;

        // Copies the linkage bits of tile to its eight neighbours: a neighbour gets the bit pointing back at tile set
        // when tile links towards it, and cleared otherwise. Border tiles and blocked tiles are left alone.
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00499F30
        // FUNCTION: STRONGHOLDCRUSADER 0x00499DC0
        void PathFindingState::mirrorPathLinkageToNeighbours(int tile, int y)
        {
            // Four directions per pass, written out, with a direction counter and a back index that step together.
            // MSVC replaces the direction counter by the back index, and the original shows that it did not know
            // the back index's start value while doing so: the four flag reads go through bases
            // `flags + k - start` computed at run time (`mov ecx, OFFSET flags+k; sub ecx, esi`). With a literal
            // start it folds them into `[esi + disp]`. Hence the start through the address of an absolute symbol;
            // it is one lower than the back index, because MSVC keeps start + 1 in the register (`mov esi, 4`).
            int* pDirectionOffset;
            int neighbour;
            int backDirection;
            int const centerTile = tile;
            int dir = 0;
            int backIndex = (int)&absoluteZero + 3; // direction + 3; + 1 is the opposite direction modulo 8
            int const linkage = (char)DAT_TileMapState.PathLinkageLayer[tile];
            pDirectionOffset = DAT_TileMapState.directionTranslationMatrix[y] + 1;
            do {
                neighbour = pDirectionOffset[-1] + centerTile;
                if ((DAT_TileMapState.LogicLayer[neighbour] & (L_BORDER | L_BORDER_EDGE)) == 0
                    && (DAT_TileMapState.LogicLayer[neighbour]
                           & (L_SEA | L_BORDER | L_BORDER_EDGE | L_ROCKY | L_BUILDING | L_TREE | L_RIVER
                               | L_CRENEL_MERLON | L_FARM_FIELD_HOP | L_FARM_FIELD_DAIRY | L_MOAT))
                        == 0) {
                    if ((linkage & (char)DAT_ClimbLogicDefinedData.BitFlagHelperForPathLinkage[dir]) == 0) {
                        backDirection = (backIndex + 1) % 8;
                        DAT_TileMapState.PathLinkageLayer[neighbour]
                            &= ~DAT_ClimbLogicDefinedData.BitFlagHelperForPathLinkage[backDirection];
                    } else {
                        backDirection = (backIndex + 1) % 8;
                        DAT_TileMapState.PathLinkageLayer[neighbour]
                            |= DAT_ClimbLogicDefinedData.BitFlagHelperForPathLinkage[backDirection];
                    }
                }
                neighbour = pDirectionOffset[0] + centerTile;
                if ((DAT_TileMapState.LogicLayer[neighbour] & (L_BORDER | L_BORDER_EDGE)) == 0
                    && (DAT_TileMapState.LogicLayer[neighbour]
                           & (L_SEA | L_BORDER | L_BORDER_EDGE | L_ROCKY | L_BUILDING | L_TREE | L_RIVER
                               | L_CRENEL_MERLON | L_FARM_FIELD_HOP | L_FARM_FIELD_DAIRY | L_MOAT))
                        == 0) {
                    if ((linkage & (char)DAT_ClimbLogicDefinedData.BitFlagHelperForPathLinkage[dir + 1]) == 0) {
                        backDirection = (backIndex + 2) % 8;
                        DAT_TileMapState.PathLinkageLayer[neighbour]
                            &= ~DAT_ClimbLogicDefinedData.BitFlagHelperForPathLinkage[backDirection];
                    } else {
                        backDirection = (backIndex + 2) % 8;
                        DAT_TileMapState.PathLinkageLayer[neighbour]
                            |= DAT_ClimbLogicDefinedData.BitFlagHelperForPathLinkage[backDirection];
                    }
                }
                neighbour = pDirectionOffset[1] + centerTile;
                if ((DAT_TileMapState.LogicLayer[neighbour] & (L_BORDER | L_BORDER_EDGE)) == 0
                    && (DAT_TileMapState.LogicLayer[neighbour]
                           & (L_SEA | L_BORDER | L_BORDER_EDGE | L_ROCKY | L_BUILDING | L_TREE | L_RIVER
                               | L_CRENEL_MERLON | L_FARM_FIELD_HOP | L_FARM_FIELD_DAIRY | L_MOAT))
                        == 0) {
                    if ((linkage & (char)DAT_ClimbLogicDefinedData.BitFlagHelperForPathLinkage[dir + 2]) == 0) {
                        backDirection = (backIndex + 3) % 8;
                        DAT_TileMapState.PathLinkageLayer[neighbour]
                            &= ~DAT_ClimbLogicDefinedData.BitFlagHelperForPathLinkage[backDirection];
                    } else {
                        backDirection = (backIndex + 3) % 8;
                        DAT_TileMapState.PathLinkageLayer[neighbour]
                            |= DAT_ClimbLogicDefinedData.BitFlagHelperForPathLinkage[backDirection];
                    }
                }
                neighbour = pDirectionOffset[2] + centerTile;
                if ((DAT_TileMapState.LogicLayer[neighbour] & (L_BORDER | L_BORDER_EDGE)) == 0
                    && (DAT_TileMapState.LogicLayer[neighbour]
                           & (L_SEA | L_BORDER | L_BORDER_EDGE | L_ROCKY | L_BUILDING | L_TREE | L_RIVER
                               | L_CRENEL_MERLON | L_FARM_FIELD_HOP | L_FARM_FIELD_DAIRY | L_MOAT))
                        == 0) {
                    if ((linkage & (char)DAT_ClimbLogicDefinedData.BitFlagHelperForPathLinkage[dir + 3]) == 0) {
                        backDirection = (backIndex + 4) % 8;
                        DAT_TileMapState.PathLinkageLayer[neighbour]
                            &= ~DAT_ClimbLogicDefinedData.BitFlagHelperForPathLinkage[backDirection];
                    } else {
                        backDirection = (backIndex + 4) % 8;
                        DAT_TileMapState.PathLinkageLayer[neighbour]
                            |= DAT_ClimbLogicDefinedData.BitFlagHelperForPathLinkage[backDirection];
                    }
                }
                pDirectionOffset += 4;
                backIndex += 4;
                dir += 4;
            } while (dir < 8);
        }

    }
}
}
