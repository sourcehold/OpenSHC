#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState/LinkageNeighbourAsm.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Navigation::Enums::PFC_SEARCH_GENERATION_LIMIT;

        // FUNCTION: STRONGHOLDCRUSADER 0x00497B80
        BOOLEnum PathFindingState::findSuitableSpawnLocationUnk(
            int x, int y, int x2, int y2, int maxIterations, BOOLEnum continuePreviousSearch)
        {
            // An else-if chain with empty arms keeps the single early return inline behind the three
            // tests like the original; guards with their own returns place it at the end of the function.
            if ((uint)x > MC_MAP_XY_LIMIT_INCLUSIVE) {
            } else if ((uint)y > MC_MAP_XY_LIMIT_INCLUSIVE) {
            } else if (DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + x] == 0) {
            } else {
                // an unreachable target caps the search
                if (x2 != -1
                    && ((uint)x2 > MC_MAP_XY_LIMIT_INCLUSIVE || (uint)y2 > MC_MAP_XY_LIMIT_INCLUSIVE
                        || DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y2 * MC_MAP_XY_LIMIT + x2] == 0)
                    && maxIterations > 500) {
                    maxIterations = 500;
                }
                if (!continuePreviousSearch) {
                    this->searchGeneration++;
                    if (this->searchGeneration > PFC_SEARCH_GENERATION_LIMIT) {
                        this->searchGeneration = 1;
                        MACRO_CALL_MEMBER(
                            OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                            sizeof(DAT_TileMapState::instance.WalkLayer), 0, DAT_TileMapState::instance.WalkLayer);
                    }
                    this->searchQueue.writeIndex = 1;
                    this->searchQueue.readIndex = 0;
                    this->searchQueue.depth = 0;
                }
                /*
                  From here to the return the original is handwritten assembly in the hand of
                  LinkageNeighbourAsm.hpp, loop head included: the queue indices are locals (the compiler
                  gives them the stack slots of the parameters that are dead by then), every layer base
                  is reloaded from its local before each use and the row position is zero-extended with
                  "mov eax, 0 / mov ax". A neighbour is only entered when its OccupancyLayer byte is zero. Unlike
                  findLinkageBasedPathOrWalkRadius there is no cap on the distance. Only the set-up and the write-back
                  are C.
                 */
                short* _yQueue = this->searchQueue.yQueue;
                int* _tilesQueue = this->searchQueue.tilesQueue;
                short* _certainPath = DAT_TileMapState::instance.CertainPathLayer;
                uchar* _occupancy = DAT_TileMapState::instance.OccupancyLayer;
                short* _walkLayer = DAT_TileMapState::instance.WalkLayer;
                uchar* _linkage = DAT_TileMapState::instance.PathLinkageLayer;
                int* _dirMatrix = &DAT_TileMapState::instance.directionTranslationMatrix[0][0];
                int _cY;
                int _tile;
                // both are set after the queue set-up below; initialising them here moves the stores and costs the
                // match
                int _cCardinalDistance;
                BOOLEnum _result;
                int _writeIndex = this->searchQueue.writeIndex;
                int _readIndex = this->searchQueue.readIndex;
                uint _curGen = (ushort)this->searchGeneration;
                int _depth = this->searchQueue.depth;
                int _target;
                _cCardinalDistance = 0;
                this->searchQueue.yQueue[0] = (short)y;
                this->searchQueue.tilesQueue[0]
                    = DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + x;
                DAT_TileMapState::instance.CertainPathLayer[this->searchQueue.tilesQueue[0]] = 1;
                _result = FALSE;
                DAT_TileMapState::instance.WalkLayer[this->searchQueue.tilesQueue[0]] = (short)this->searchGeneration;
                if (x2 == -1) {
                    _target = 0;
                } else {
                    _target = DAT_ViewportRenderState::instance.translationMatrix[y2].addXgetTile + x2;
                }
                // clang-format off
            __asm {
            fssl_loop:
                mov ecx, _readIndex
                cmp ecx, _writeIndex
                je fssl_exit
                mov eax, _depth
                cmp eax, maxIterations
                jge fssl_exit
                add dword ptr _depth, 1
                mov esi, _tilesQueue
                mov edx, dword ptr [esi + ecx*4]
                mov _tile, edx
                cmp edx, _target
                je fssl_found
                mov esi, _certainPath
                mov bx, word ptr [esi + edx*2]
                add bx, 1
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
            MACRO_LINKAGE_PUSH_FREE(1, w, _writeIndex, -2, -1, 0x40, MACRO_ASM_SAME, MACRO_ASM_DEC, MACRO_ASM_SAME)
            MACRO_LINKAGE_PUSH_FREE(1, e, _writeIndex, +2, +1, 0x04, MACRO_ASM_SAME, MACRO_ASM_INC, MACRO_ASM_SAME)
            __asm mov eax, _cY
            __asm shl eax, 3
            __asm mov esi, _dirMatrix
            __asm add edx, dword ptr [esi + eax*4]
            MACRO_LINKAGE_PUSH_FREE(1, n, _writeIndex, 0, 0, 0x01, MACRO_ASM_SAME, MACRO_ASM_SAME, MACRO_ASM_DEC)
            MACRO_LINKAGE_PUSH_FREE(1, nw, _writeIndex, -2, -1, 0x80, MACRO_ASM_DIAGONAL, MACRO_ASM_DEC, MACRO_ASM_DEC)
            MACRO_LINKAGE_PUSH_FREE(1, ne, _writeIndex, +2, +1, 0x02, MACRO_ASM_DIAGONAL, MACRO_ASM_INC, MACRO_ASM_DEC)
            __asm mov edx, _tile
            __asm mov eax, _cY
            __asm shl eax, 3
            __asm add eax, 4
            __asm mov esi, _dirMatrix
            __asm add edx, dword ptr [esi + eax*4]
            MACRO_LINKAGE_PUSH_FREE(1, s, _writeIndex, 0, 0, 0x10, MACRO_ASM_SAME, MACRO_ASM_SAME, MACRO_ASM_INC)
            MACRO_LINKAGE_PUSH_FREE(1, sw, _writeIndex, -2, -1, 0x20, MACRO_ASM_DIAGONAL, MACRO_ASM_DEC, MACRO_ASM_INC)
            MACRO_LINKAGE_PUSH_FREE(1, se, _writeIndex, +2, +1, 0x08, MACRO_ASM_DIAGONAL, MACRO_ASM_INC, MACRO_ASM_INC)
            __asm {
                add dword ptr _readIndex, 1
                jmp fssl_loop
            fssl_found:
                mov dword ptr _result, 1
            fssl_exit:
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
