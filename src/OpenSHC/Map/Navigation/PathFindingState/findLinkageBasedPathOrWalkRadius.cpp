#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState/LinkageNeighbourAsm.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
#ifdef OPENSHC_PERFORMANCE
#include "OpenSHC/Map/Navigation/PathFindingState/LinkageSearch.hpp"
#endif

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Navigation::Enums::PFC_SEARCH_GENERATION_LIMIT;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        /*
          Breadth-first search over the PathLinkageLayer from (x, y): can (x2, y2) be reached? Diagonal steps cost 2,
          cardinal steps 1. x2 == -1 searches without a target. maxIterations limits the number of dequeued tiles;
          continuePreviousSearch keeps the queue and the search generation of the previous call.
          Returns TRUE when the target tile was dequeued.
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x00497740
        BOOLEnum PathFindingState::findLinkageBasedPathOrWalkRadius(
            uint x, uint y, uint x2, uint y2, int maxIterations, BOOLEnum continuePreviousSearch)
        {
            // An empty arm keeps the single early return inline behind the test like the original; a guard
            // with its own return places it at the end of the function.
            if (!DAT_ViewportRenderState.xyAreValid(x, y)) {
            } else {
                // an unreachable target caps the search at 500 steps
                if (x2 != -1
                    && (x2 > MC_MAP_XY_LIMIT_INCLUSIVE || y2 > MC_MAP_XY_LIMIT_INCLUSIVE
                        || DAT_ViewportRenderState.validTiles[y2 * MC_MAP_XY_LIMIT + x2] == 0)
                    && maxIterations > 500) {
                    maxIterations = 500;
                }
                if (!continuePreviousSearch) {
                    this->searchGeneration++;
                    if (this->searchGeneration > PFC_SEARCH_GENERATION_LIMIT) {
                        this->searchGeneration = 1;
                        DAT_LowLevelMemory.fillMemory_ByteValue(
                            sizeof(DAT_TileMapState.WalkLayer), 0, DAT_TileMapState.WalkLayer);
                    }
                    this->searchQueue.writeIndex = 1;
                    this->searchQueue.readIndex = 0;
                    this->searchQueue.depth = 0;
                }
                /*
                  From here to the return the original is handwritten assembly in the hand of
                  LinkageNeighbourAsm.hpp, including the loop head: the queue indices are locals (the
                  compiler gives them the stack slots of the parameters that are dead by then), every
                  layer base is reloaded from its local before each use, the row position is zero-extended
                  with "mov eax, 0 / mov ax" and the distance is kept in bx. Only the local set-up before
                  the loop and the write-back after it are C.
                 */
                short* _yQueue = this->searchQueue.yQueue;
                int* _tilesQueue = this->searchQueue.tilesQueue;
                short* _certainPath = DAT_TileMapState.CertainPathLayer;
                short* _walkLayer = DAT_TileMapState.WalkLayer;
                uchar* _linkage = DAT_TileMapState.PathLinkageLayer;
                int* _dirMatrix = &DAT_TileMapState.directionTranslationMatrix[0][0];
                int _cY;
                int _tile;
                // Where the two are set matters. The distance is cleared between the reads below, where no register is
                // free for the zero: the original stores an immediate there. The result is cleared in front of the
                // queue set-up: from there on the zero has a register (edx), which the set-up then cannot use.
                int _cCardinalDistance;
                BOOLEnum _result;
                int _writeIndex = this->searchQueue.writeIndex;
                int _readIndex = this->searchQueue.readIndex;
                uint _curGen = (ushort)this->searchGeneration;
                _cCardinalDistance = 0;
                int _depth = this->searchQueue.depth;
                int _target;
                _result = FALSE;
                this->searchQueue.yQueue[0] = (short)y;
                this->searchQueue.tilesQueue[0] = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
                DAT_TileMapState.CertainPathLayer[this->searchQueue.tilesQueue[0]] = 1;
                DAT_TileMapState.WalkLayer[this->searchQueue.tilesQueue[0]] = (short)this->searchGeneration;
                if (x2 == -1) {
                    _target = 0;
                } else {
                    _target = DAT_ViewportRenderState.translationMatrix[y2].addXgetTile + x2;
                }
#ifdef OPENSHC_PERFORMANCE
                // Not in the original: the same search in C++. Only a continued one still uses the assembly.
                if (!continuePreviousSearch) {
                    return LinkageSearch::run<false>(*this, x, y, _target, maxIterations, 800);
                }
#endif
                // clang-format off
            __asm {
            flr_loop:
                mov ecx, _readIndex
                cmp ecx, _writeIndex
                je flr_exit
                mov eax, _depth
                cmp eax, maxIterations
                jge flr_exit
                add dword ptr _depth, 1
                mov esi, _tilesQueue
                mov edx, dword ptr [esi + ecx*4]
                mov _tile, edx
                cmp edx, _target
                je flr_found
                mov esi, _certainPath
                mov bx, word ptr [esi + edx*2]
                add bx, 1
                cmp bx, 0x320
                jge flr_exit
                mov word ptr _cCardinalDistance, bx
                mov esi, _yQueue
                mov eax, 0
                mov ax, word ptr [esi + ecx*2]
                mov _cY, eax
                mov edi, _walkLayer
                mov edx, _tile
                mov esi, _linkage
                mov bl, byte ptr [esi + edx]
            }
            MACRO_LINKAGE_PUSH(1, w, _writeIndex, -2, 64, MACRO_ASM_SAME, MACRO_ASM_DEC, MACRO_ASM_SAME)
            MACRO_LINKAGE_PUSH(1, e, _writeIndex, +2, 4, MACRO_ASM_SAME, MACRO_ASM_INC, MACRO_ASM_SAME)
            __asm mov eax, _cY
            __asm shl eax, 3
            __asm mov esi, _dirMatrix
            __asm add edx, dword ptr [esi + eax*4]
            MACRO_LINKAGE_PUSH(1, n, _writeIndex, 0, 1, MACRO_ASM_SAME, MACRO_ASM_SAME, MACRO_ASM_DEC)
            MACRO_LINKAGE_PUSH(1, nw, _writeIndex, -2, 128, MACRO_ASM_DIAGONAL, MACRO_ASM_DEC, MACRO_ASM_DEC)
            MACRO_LINKAGE_PUSH(1, ne, _writeIndex, +2, 2, MACRO_ASM_DIAGONAL, MACRO_ASM_INC, MACRO_ASM_DEC)
            __asm mov edx, _tile
            __asm mov eax, _cY
            __asm shl eax, 3
            __asm add eax, 4
            __asm mov esi, _dirMatrix
            __asm add edx, dword ptr [esi + eax*4]
            MACRO_LINKAGE_PUSH(1, s, _writeIndex, 0, 16, MACRO_ASM_SAME, MACRO_ASM_SAME, MACRO_ASM_INC)
            MACRO_LINKAGE_PUSH(1, sw, _writeIndex, -2, 32, MACRO_ASM_DIAGONAL, MACRO_ASM_DEC, MACRO_ASM_INC)
            MACRO_LINKAGE_PUSH(1, se, _writeIndex, +2, 8, MACRO_ASM_DIAGONAL, MACRO_ASM_INC, MACRO_ASM_INC)
            __asm {
                add dword ptr _readIndex, 1
                jmp flr_loop
            flr_found:
                mov dword ptr _result, 1
            flr_exit:
            }
                // clang-format on
                this->searchQueue.writeIndex = _writeIndex;
                this->searchQueue.readIndex = _readIndex;
                this->searchQueue.depth = _depth;
                return _result;
            }
            return FALSE;
        }

    }
}
}
