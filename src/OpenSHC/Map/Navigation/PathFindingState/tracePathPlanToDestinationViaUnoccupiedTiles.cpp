#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"

#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADER 0x0049A370
        BOOLEnum PathFindingState::tracePathPlanToDestinationViaUnoccupiedTiles(uint x, uint y, uint destX, uint destY)
        {
            bool const onMap = x <= MC_MAP_XY_LIMIT_MIN_1 && y <= MC_MAP_XY_LIMIT_MIN_1
                && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + x] != 0;
            if (!onMap) {
                return FALSE;
            }
            bool const targetOnMap = destX <= MC_MAP_XY_LIMIT_MIN_1 && destY <= MC_MAP_XY_LIMIT_MIN_1
                && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[destY * MC_MAP_XY_LIMIT + destX] != 0;
            if (!targetOnMap) {
                return FALSE;
            }
            ++this->searchGeneration;
            if (Enums::PFC_SEARCH_GENERATION_LIMIT < this->searchGeneration) {
                this->searchGeneration = 1;
                MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                    sizeof(DAT_TileMapState::instance.WalkLayer), 0, &DAT_TileMapState::instance.WalkLayer[0]);
            }
            int _steps = 0;
            BOOLEnum _reached = FALSE;
            // named so on purpose: under another name the frame's slots move
            int _heading = 0;
            // the low 16 bits, which the walk stores into WalkLayer
            uint const _generation = (ushort)this->searchGeneration;
            int const _fireCount = DAT_EntityState::instance.fireCount;
            int const _tile = DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + x;
            int const _destTile = DAT_ViewportRenderState::instance.translationMatrix[destY].addXgetTile + destX;
            // the walk reaches the layers through these: an asm operand cannot name a resolver global
            uchar* const _occupancyLayer = DAT_TileMapState::instance.OccupancyLayer;
            short* const _walkLayer = DAT_TileMapState::instance.WalkLayer;
            uchar* const _linkageLayer = DAT_TileMapState::instance.PathLinkageLayer;
            int* const _directionMatrix = &DAT_TileMapState::instance.directionTranslationMatrix[0][0];
            Point8* const _cardinalOffsets = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix;
            byte* const _pathPlan = this->searchQueue.ptrPathPlan;
            int _pathPlanIndex = this->searchQueue.pathPlanIndex;
            // handwritten assembly in the original: x, y, the tile and the walk layer live in ebx, ecx, edx and edi
            // clang-format off
            __asm {
                mov edi, _walkLayer
                mov ebx, x
                mov ecx, y
                mov edx, _tile
            trace_loop:
                add dword ptr _steps, 1
                cmp dword ptr _steps, 400
                jge trace_exit
                mov ax, word ptr _generation
                mov word ptr [edi + edx*2], ax
                mov eax, _destTile
                cmp edx, eax
                je trace_found
                mov eax, _fireCount
                cmp eax, 0
                je trace_links
                mov esi, _occupancyLayer
                mov al, byte ptr [esi + edx]
                cmp al, 0
                jne trace_exit
            trace_links:
                mov esi, _linkageLayer
                mov al, byte ptr [esi + edx]
                cmp ecx, destY
                jg trace_y_greater
                jl trace_y_less
                cmp ebx, destX
                jg trace_dir6
                jl trace_dir2
                jmp trace_exit
            trace_dir6:
                mov dword ptr _heading, 6
                test al, 0x40
                je trace_exit
                jmp trace_step
            trace_dir2:
                mov dword ptr _heading, 2
                test al, 4
                je trace_exit
                jmp trace_step
            trace_y_greater:
                cmp ebx, destX
                jg trace_dir7
                jl trace_dir1
                mov dword ptr _heading, 0
                test al, 1
                je trace_exit
                jmp trace_step
            trace_dir7:
                mov dword ptr _heading, 7
                test al, 0x80
                je trace_exit
                jmp trace_step
            trace_dir1:
                mov dword ptr _heading, 1
                test al, 2
                je trace_exit
                jmp trace_step
            trace_y_less:
                cmp ebx, destX
                jg trace_dir5
                jl trace_dir3
                mov dword ptr _heading, 4
                test al, 0x10
                je trace_exit
                jmp trace_step
            trace_dir5:
                mov dword ptr _heading, 5
                test al, 0x20
                je trace_exit
                jmp trace_step
            trace_dir3:
                mov dword ptr _heading, 3
                test al, 8
                je trace_exit
                jmp trace_step
            trace_step:
                mov eax, ecx
                shl eax, 3
                add eax, _heading
                shl eax, 2
                mov esi, _directionMatrix
                add edx, dword ptr [esi + eax]
                mov esi, _cardinalOffsets
                mov eax, _heading
                add ebx, dword ptr [esi + eax*8]Point8.int_.xOffset
                add ecx, dword ptr [esi + eax*8]Point8.int_.yOffset
                mov eax, _pathPlanIndex
                mov esi, _pathPlan
                add dword ptr _pathPlanIndex, 1
                test eax, 1
                je trace_even_slot
                shr eax, 1
                add esi, eax
                mov eax, _heading
                shl eax, 4
                and byte ptr [esi], 0xf
                or byte ptr [esi], al
                jmp trace_loop
            trace_even_slot:
                shr eax, 1
                add esi, eax
                mov eax, _heading
                mov byte ptr [esi], al
                jmp trace_loop
            trace_found:
                mov dword ptr _reached, 1
            trace_exit:
            }
            // clang-format on
            this->searchQueue.pathPlanIndex = _pathPlanIndex;
            return _reached;
        }

    }
}
}
