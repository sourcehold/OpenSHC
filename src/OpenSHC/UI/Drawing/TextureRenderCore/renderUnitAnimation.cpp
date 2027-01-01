#include "../TextureRenderCore.hpp"

#include "OpenSHC/IO/Graphics/TgxToken.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"

#include "OpenSHC/Globals/DAT_BlendingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_CurrentlyRenderedSpriteID.hpp"
#include "OpenSHC/Globals/DAT_RenderedUnitOwner.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/PTR_ARRAY_00c9a490.hpp"
#include "OpenSHC/Globals/PTR_ARRAY_Unknown_UnitGMHeights.hpp"

#ifdef OPENSHC_PERFORMANCE
#include "HalfSprites.hpp"
#endif

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        using OpenSHC::IO::Graphics::TT_REPEATING_PIXELS;
        using OpenSHC::IO::Graphics::TT_STREAM_OF_PIXELS;
        using OpenSHC::IO::Graphics::TT_TGX_PIXEL_HEADER;
        using OpenSHC::IO::Graphics::TT_TGX_PIXEL_LENGTH;
        using OpenSHC::IO::Graphics::TT_TRANSPARENT_PIXELS;

        // The drawing loops are handwritten assembly in the original, transcribed here from the binary. They jump
        // through two tables of handlers, one per pixel count, which the asm fills on the first call.

        // FUNCTION: STRONGHOLDCRUSADER 0x0044fbf0
        void TextureRenderCore::renderUnitAnimation(
            int xPosition, int yPosition, int width, int height, byte* imageAddress)
        {
            // c2 orders these stack slots by a hash of the names, so the names are picked to give the original's frame
            short* playerPalette;
            int heightEnd;
            void** repeatHandlers = PTR_ARRAY_00c9a490;
            int rowPitch;
            int heightBegin;
            void** streamLabels = PTR_ARRAY_Unknown_UnitGMHeights;
            int rowJump;
            if (height <= 0) {
                return;
            }
            if (DAT_RenderedUnitOwner == 1) {
                DAT_RenderedUnitOwner = 4;
            } else if (DAT_RenderedUnitOwner == 4) {
                DAT_RenderedUnitOwner = 1;
            }
            // Row 0 plus 256 per colour: indexing the row directly scales by 512 in one shift, the original does not
            if (this->ownerIsPaletteIndex != 0) {
                playerPalette = this->gmFileHeaderColorpaletteArray[DAT_CurrentlyRenderedSpriteID].colorPalette[0]
                    + DAT_RenderedUnitOwner * 256;
            } else {
                playerPalette = this->gmFileHeaderColorpaletteArray[DAT_CurrentlyRenderedSpriteID].colorPalette[0]
                    + DAT_BlendingDefinedData.PlayerSlotUnitColor[DAT_RenderedUnitOwner] * 256;
            }
            if (this->colorPaletteOverride != 0) {
                playerPalette = (short*)this->colorPaletteOverride;
            }
#ifdef OPENSHC_PERFORMANCE
            if (DAT_TextureRenderCoreObject.isZoom2) {
                PalettePixels pixels;
                pixels.palette = (ushort const*)playerPalette;
                if (HalfSprites<PalettePixels>::draw(
                        pixels, imageAddress, xPosition, yPosition, height, xPosition & 1)) {
                    return;
                }
            }
#endif
            if (!DAT_TextureRenderCoreObject.isZoom2) {
                if (this->drawBufferChoiceValue != OpenSHC::Rendering::Enums::RT_SCREEN_MENU) {
                    DAT_TextureRenderCoreObject.currentRenderSurface = DAT_WindowAndDirectDraw.surfacePointer_mapGame;
                    rowJump = 4056 * 2;
                    rowPitch = 4056 * 2;
                    heightBegin = this->mapGameSurfaceHeightRange.start;
                    heightEnd = this->mapGameSurfaceHeightRange.end;
                } else {
                    DAT_TextureRenderCoreObject.currentRenderSurface
                        = DAT_WindowAndDirectDraw.surfacePointer_screenMenu;
                    rowJump = DAT_WindowAndDirectDraw.byteSizeOfOneHorizontalLine;
                    rowPitch = DAT_WindowAndDirectDraw.byteSizeOfOneHorizontalLine;
                    heightBegin = this->screenMenuSurfaceHeightRange.start;
                    heightEnd = this->screenMenuSurfaceHeightRange.end;
                }
                if (yPosition + height > heightEnd) {
                    // Spelled as the original computes it: heightEnd - yPosition drops the sum and loses the match
                    height -= (yPosition + height - heightEnd);
                    if (height <= 0) {
                        return;
                    }
                }
                // clang-format off
                __asm {
                    mov edi, repeatHandlers
                    mov eax, 0
                    cmp dword ptr [edi], eax
                    je init_handlers
                handlers_ready:
                    mov esi, imageAddress
                    mov edi, DAT_TextureRenderCoreObject.currentRenderSurface
                    mov eax, xPosition
                    cmp eax, 0
                    jl done
                    add eax, eax
                    add edi, eax
                    mov eax, yPosition
                    mov ebx, heightBegin
                    cmp eax, ebx
                    jge add_y_offset
                    sub ebx, eax
                    mov eax, ebx
                    cmp height, eax
                    jle done
                    sub height, eax
                skip_token:
                    mov ecx, 0
                    mov bl, byte ptr [esi]
                    mov cl, byte ptr [esi]
                    and bl, TT_TGX_PIXEL_HEADER
                    and cl, TT_TGX_PIXEL_LENGTH
                    add esi, 1
                    cmp bl, TT_TRANSPARENT_PIXELS
                    je skip_token
                    cmp bl, TT_STREAM_OF_PIXELS
                    je skip_stream
                    cmp bl, TT_REPEATING_PIXELS
                    je skip_repeating
                    jmp skip_newline
                skip_stream:
                    add ecx, 1
                    add esi, ecx
                    jmp skip_token
                skip_repeating:
                    add esi, 1
                    jmp skip_token
                skip_newline:
                    sub eax, 1
                    cmp eax, 0
                    jg skip_token
                    mov eax, heightBegin
                add_y_offset:
                    mov edx, rowPitch
                    mul edx
                    add edi, eax
                    mov edx, playerPalette
                draw_row:
                    push edi
                draw_token:
                    mov ecx, 0
                    mov al, byte ptr [esi]
                    mov cl, byte ptr [esi]
                    and al, TT_TGX_PIXEL_HEADER
                    and cl, TT_TGX_PIXEL_LENGTH
                    add esi, 1
                    cmp al, TT_TRANSPARENT_PIXELS
                    je transparent
                    cmp al, TT_STREAM_OF_PIXELS
                    je stream
                    cmp al, TT_REPEATING_PIXELS
                    je repeating
                    pop edi
                    add edi, rowJump
                    sub height, 1
                    cmp height, 0
                    jg draw_row
                    jmp done
                transparent:
                    add ecx, 1
                    add ecx, ecx
                    add edi, ecx
                    jmp draw_token
                repeating:
                    mov ebx, 0
                    mov eax, 0
                    mov bl, byte ptr [esi]
                    mov ax, word ptr [edx + ebx*2]
                    mov bx, ax
                    shl ebx, 0x10
                    add eax, ebx
                    add esi, 1
                    jmp dword ptr [ecx*4 + PTR_ARRAY_00c9a490]
                stream:
                    mov ebx, 0
                    mov eax, 0
                    jmp dword ptr [ecx*4 + PTR_ARRAY_Unknown_UnitGMHeights]
                stream_1:
                    mov al, byte ptr [esi]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    add esi, 1
                    add edi, 2
                    jmp draw_token
                stream_2:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    add esi, 2
                    add edi, 4
                    jmp draw_token
                stream_3:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    add esi, 3
                    add edi, 6
                    jmp draw_token
                stream_4:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    add esi, 4
                    add edi, 8
                    jmp draw_token
                stream_5:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov al, byte ptr [esi + 4]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 8], cx
                    add esi, 5
                    add edi, 0xa
                    jmp draw_token
                stream_6:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov al, byte ptr [esi + 4]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    mov bl, byte ptr [esi + 5]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 8], cx
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xa], cx
                    add esi, 6
                    add edi, 0xc
                    jmp draw_token
                stream_7:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov al, byte ptr [esi + 4]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    mov bl, byte ptr [esi + 5]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 8], cx
                    mov al, byte ptr [esi + 6]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xa], cx
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0xc], cx
                    add esi, 7
                    add edi, 0xe
                    jmp draw_token
                stream_8:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov al, byte ptr [esi + 4]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    mov bl, byte ptr [esi + 5]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 8], cx
                    mov al, byte ptr [esi + 6]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xa], cx
                    mov bl, byte ptr [esi + 7]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0xc], cx
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xe], cx
                    add esi, 8
                    add edi, 0x10
                    jmp draw_token
                stream_9:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov al, byte ptr [esi + 4]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    mov bl, byte ptr [esi + 5]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 8], cx
                    mov al, byte ptr [esi + 6]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xa], cx
                    mov bl, byte ptr [esi + 7]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0xc], cx
                    mov al, byte ptr [esi + 8]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xe], cx
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x10], cx
                    add esi, 9
                    add edi, 0x12
                    jmp draw_token
                stream_10:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov al, byte ptr [esi + 4]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    mov bl, byte ptr [esi + 5]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 8], cx
                    mov al, byte ptr [esi + 6]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xa], cx
                    mov bl, byte ptr [esi + 7]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0xc], cx
                    mov al, byte ptr [esi + 8]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xe], cx
                    mov bl, byte ptr [esi + 9]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x10], cx
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x12], cx
                    add esi, 0xa
                    add edi, 0x14
                    jmp draw_token
                stream_11:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov al, byte ptr [esi + 4]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    mov bl, byte ptr [esi + 5]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 8], cx
                    mov al, byte ptr [esi + 6]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xa], cx
                    mov bl, byte ptr [esi + 7]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0xc], cx
                    mov al, byte ptr [esi + 8]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xe], cx
                    mov bl, byte ptr [esi + 9]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x10], cx
                    mov al, byte ptr [esi + 0xa]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x12], cx
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x14], cx
                    add esi, 0xb
                    add edi, 0x16
                    jmp draw_token
                stream_12:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov al, byte ptr [esi + 4]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    mov bl, byte ptr [esi + 5]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 8], cx
                    mov al, byte ptr [esi + 6]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xa], cx
                    mov bl, byte ptr [esi + 7]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0xc], cx
                    mov al, byte ptr [esi + 8]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xe], cx
                    mov bl, byte ptr [esi + 9]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x10], cx
                    mov al, byte ptr [esi + 0xa]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x12], cx
                    mov bl, byte ptr [esi + 0xb]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x14], cx
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x16], cx
                    add esi, 0xc
                    add edi, 0x18
                    jmp draw_token
                stream_13:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov al, byte ptr [esi + 4]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    mov bl, byte ptr [esi + 5]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 8], cx
                    mov al, byte ptr [esi + 6]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xa], cx
                    mov bl, byte ptr [esi + 7]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0xc], cx
                    mov al, byte ptr [esi + 8]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xe], cx
                    mov bl, byte ptr [esi + 9]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x10], cx
                    mov al, byte ptr [esi + 0xa]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x12], cx
                    mov bl, byte ptr [esi + 0xb]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x14], cx
                    mov al, byte ptr [esi + 0xc]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x16], cx
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x18], cx
                    add esi, 0xd
                    add edi, 0x1a
                    jmp draw_token
                stream_14:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov al, byte ptr [esi + 4]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    mov bl, byte ptr [esi + 5]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 8], cx
                    mov al, byte ptr [esi + 6]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xa], cx
                    mov bl, byte ptr [esi + 7]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0xc], cx
                    mov al, byte ptr [esi + 8]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xe], cx
                    mov bl, byte ptr [esi + 9]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x10], cx
                    mov al, byte ptr [esi + 0xa]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x12], cx
                    mov bl, byte ptr [esi + 0xb]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x14], cx
                    mov al, byte ptr [esi + 0xc]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x16], cx
                    mov bl, byte ptr [esi + 0xd]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x18], cx
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1a], cx
                    add esi, 0xe
                    add edi, 0x1c
                    jmp draw_token
                stream_15:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov al, byte ptr [esi + 4]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    mov bl, byte ptr [esi + 5]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 8], cx
                    mov al, byte ptr [esi + 6]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xa], cx
                    mov bl, byte ptr [esi + 7]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0xc], cx
                    mov al, byte ptr [esi + 8]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xe], cx
                    mov bl, byte ptr [esi + 9]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x10], cx
                    mov al, byte ptr [esi + 0xa]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x12], cx
                    mov bl, byte ptr [esi + 0xb]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x14], cx
                    mov al, byte ptr [esi + 0xc]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x16], cx
                    mov bl, byte ptr [esi + 0xd]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x18], cx
                    mov al, byte ptr [esi + 0xe]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1a], cx
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x1c], cx
                    add esi, 0xf
                    add edi, 0x1e
                    jmp draw_token
                stream_16:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov al, byte ptr [esi + 4]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    mov bl, byte ptr [esi + 5]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 8], cx
                    mov al, byte ptr [esi + 6]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xa], cx
                    mov bl, byte ptr [esi + 7]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0xc], cx
                    mov al, byte ptr [esi + 8]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xe], cx
                    mov bl, byte ptr [esi + 9]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x10], cx
                    mov al, byte ptr [esi + 0xa]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x12], cx
                    mov bl, byte ptr [esi + 0xb]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x14], cx
                    mov al, byte ptr [esi + 0xc]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x16], cx
                    mov bl, byte ptr [esi + 0xd]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x18], cx
                    mov al, byte ptr [esi + 0xe]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1a], cx
                    mov bl, byte ptr [esi + 0xf]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x1c], cx
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1e], cx
                    add esi, 0x10
                    add edi, 0x20
                    jmp draw_token
                stream_17:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov al, byte ptr [esi + 4]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    mov bl, byte ptr [esi + 5]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 8], cx
                    mov al, byte ptr [esi + 6]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xa], cx
                    mov bl, byte ptr [esi + 7]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0xc], cx
                    mov al, byte ptr [esi + 8]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xe], cx
                    mov bl, byte ptr [esi + 9]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x10], cx
                    mov al, byte ptr [esi + 0xa]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x12], cx
                    mov bl, byte ptr [esi + 0xb]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x14], cx
                    mov al, byte ptr [esi + 0xc]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x16], cx
                    mov bl, byte ptr [esi + 0xd]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x18], cx
                    mov al, byte ptr [esi + 0xe]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1a], cx
                    mov bl, byte ptr [esi + 0xf]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x1c], cx
                    mov al, byte ptr [esi + 0x10]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1e], cx
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x20], cx
                    add esi, 0x11
                    add edi, 0x22
                    jmp draw_token
                stream_18:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov al, byte ptr [esi + 4]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    mov bl, byte ptr [esi + 5]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 8], cx
                    mov al, byte ptr [esi + 6]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xa], cx
                    mov bl, byte ptr [esi + 7]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0xc], cx
                    mov al, byte ptr [esi + 8]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xe], cx
                    mov bl, byte ptr [esi + 9]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x10], cx
                    mov al, byte ptr [esi + 0xa]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x12], cx
                    mov bl, byte ptr [esi + 0xb]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x14], cx
                    mov al, byte ptr [esi + 0xc]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x16], cx
                    mov bl, byte ptr [esi + 0xd]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x18], cx
                    mov al, byte ptr [esi + 0xe]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1a], cx
                    mov bl, byte ptr [esi + 0xf]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x1c], cx
                    mov al, byte ptr [esi + 0x10]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1e], cx
                    mov bl, byte ptr [esi + 0x11]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x20], cx
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x22], cx
                    add esi, 0x12
                    add edi, 0x24
                    jmp draw_token
                stream_19:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov al, byte ptr [esi + 4]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    mov bl, byte ptr [esi + 5]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 8], cx
                    mov al, byte ptr [esi + 6]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xa], cx
                    mov bl, byte ptr [esi + 7]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0xc], cx
                    mov al, byte ptr [esi + 8]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xe], cx
                    mov bl, byte ptr [esi + 9]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x10], cx
                    mov al, byte ptr [esi + 0xa]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x12], cx
                    mov bl, byte ptr [esi + 0xb]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x14], cx
                    mov al, byte ptr [esi + 0xc]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x16], cx
                    mov bl, byte ptr [esi + 0xd]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x18], cx
                    mov al, byte ptr [esi + 0xe]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1a], cx
                    mov bl, byte ptr [esi + 0xf]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x1c], cx
                    mov al, byte ptr [esi + 0x10]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1e], cx
                    mov bl, byte ptr [esi + 0x11]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x20], cx
                    mov al, byte ptr [esi + 0x12]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x22], cx
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x24], cx
                    add esi, 0x13
                    add edi, 0x26
                    jmp draw_token
                stream_20:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov al, byte ptr [esi + 4]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    mov bl, byte ptr [esi + 5]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 8], cx
                    mov al, byte ptr [esi + 6]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xa], cx
                    mov bl, byte ptr [esi + 7]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0xc], cx
                    mov al, byte ptr [esi + 8]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xe], cx
                    mov bl, byte ptr [esi + 9]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x10], cx
                    mov al, byte ptr [esi + 0xa]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x12], cx
                    mov bl, byte ptr [esi + 0xb]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x14], cx
                    mov al, byte ptr [esi + 0xc]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x16], cx
                    mov bl, byte ptr [esi + 0xd]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x18], cx
                    mov al, byte ptr [esi + 0xe]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1a], cx
                    mov bl, byte ptr [esi + 0xf]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x1c], cx
                    mov al, byte ptr [esi + 0x10]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1e], cx
                    mov bl, byte ptr [esi + 0x11]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x20], cx
                    mov al, byte ptr [esi + 0x12]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x22], cx
                    mov bl, byte ptr [esi + 0x13]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x24], cx
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x26], cx
                    add esi, 0x14
                    add edi, 0x28
                    jmp draw_token
                stream_21:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov al, byte ptr [esi + 4]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    mov bl, byte ptr [esi + 5]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 8], cx
                    mov al, byte ptr [esi + 6]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xa], cx
                    mov bl, byte ptr [esi + 7]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0xc], cx
                    mov al, byte ptr [esi + 8]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xe], cx
                    mov bl, byte ptr [esi + 9]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x10], cx
                    mov al, byte ptr [esi + 0xa]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x12], cx
                    mov bl, byte ptr [esi + 0xb]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x14], cx
                    mov al, byte ptr [esi + 0xc]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x16], cx
                    mov bl, byte ptr [esi + 0xd]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x18], cx
                    mov al, byte ptr [esi + 0xe]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1a], cx
                    mov bl, byte ptr [esi + 0xf]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x1c], cx
                    mov al, byte ptr [esi + 0x10]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1e], cx
                    mov bl, byte ptr [esi + 0x11]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x20], cx
                    mov al, byte ptr [esi + 0x12]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x22], cx
                    mov bl, byte ptr [esi + 0x13]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x24], cx
                    mov al, byte ptr [esi + 0x14]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x26], cx
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x28], cx
                    add esi, 0x15
                    add edi, 0x2a
                    jmp draw_token
                stream_22:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov al, byte ptr [esi + 4]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    mov bl, byte ptr [esi + 5]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 8], cx
                    mov al, byte ptr [esi + 6]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xa], cx
                    mov bl, byte ptr [esi + 7]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0xc], cx
                    mov al, byte ptr [esi + 8]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xe], cx
                    mov bl, byte ptr [esi + 9]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x10], cx
                    mov al, byte ptr [esi + 0xa]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x12], cx
                    mov bl, byte ptr [esi + 0xb]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x14], cx
                    mov al, byte ptr [esi + 0xc]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x16], cx
                    mov bl, byte ptr [esi + 0xd]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x18], cx
                    mov al, byte ptr [esi + 0xe]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1a], cx
                    mov bl, byte ptr [esi + 0xf]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x1c], cx
                    mov al, byte ptr [esi + 0x10]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1e], cx
                    mov bl, byte ptr [esi + 0x11]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x20], cx
                    mov al, byte ptr [esi + 0x12]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x22], cx
                    mov bl, byte ptr [esi + 0x13]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x24], cx
                    mov al, byte ptr [esi + 0x14]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x26], cx
                    mov bl, byte ptr [esi + 0x15]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x28], cx
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x2a], cx
                    add esi, 0x16
                    add edi, 0x2c
                    jmp draw_token
                stream_23:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov al, byte ptr [esi + 4]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    mov bl, byte ptr [esi + 5]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 8], cx
                    mov al, byte ptr [esi + 6]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xa], cx
                    mov bl, byte ptr [esi + 7]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0xc], cx
                    mov al, byte ptr [esi + 8]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xe], cx
                    mov bl, byte ptr [esi + 9]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x10], cx
                    mov al, byte ptr [esi + 0xa]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x12], cx
                    mov bl, byte ptr [esi + 0xb]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x14], cx
                    mov al, byte ptr [esi + 0xc]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x16], cx
                    mov bl, byte ptr [esi + 0xd]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x18], cx
                    mov al, byte ptr [esi + 0xe]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1a], cx
                    mov bl, byte ptr [esi + 0xf]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x1c], cx
                    mov al, byte ptr [esi + 0x10]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1e], cx
                    mov bl, byte ptr [esi + 0x11]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x20], cx
                    mov al, byte ptr [esi + 0x12]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x22], cx
                    mov bl, byte ptr [esi + 0x13]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x24], cx
                    mov al, byte ptr [esi + 0x14]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x26], cx
                    mov bl, byte ptr [esi + 0x15]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x28], cx
                    mov al, byte ptr [esi + 0x16]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x2a], cx
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x2c], cx
                    add esi, 0x17
                    add edi, 0x2e
                    jmp draw_token
                stream_24:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov al, byte ptr [esi + 4]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    mov bl, byte ptr [esi + 5]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 8], cx
                    mov al, byte ptr [esi + 6]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xa], cx
                    mov bl, byte ptr [esi + 7]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0xc], cx
                    mov al, byte ptr [esi + 8]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xe], cx
                    mov bl, byte ptr [esi + 9]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x10], cx
                    mov al, byte ptr [esi + 0xa]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x12], cx
                    mov bl, byte ptr [esi + 0xb]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x14], cx
                    mov al, byte ptr [esi + 0xc]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x16], cx
                    mov bl, byte ptr [esi + 0xd]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x18], cx
                    mov al, byte ptr [esi + 0xe]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1a], cx
                    mov bl, byte ptr [esi + 0xf]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x1c], cx
                    mov al, byte ptr [esi + 0x10]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1e], cx
                    mov bl, byte ptr [esi + 0x11]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x20], cx
                    mov al, byte ptr [esi + 0x12]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x22], cx
                    mov bl, byte ptr [esi + 0x13]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x24], cx
                    mov al, byte ptr [esi + 0x14]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x26], cx
                    mov bl, byte ptr [esi + 0x15]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x28], cx
                    mov al, byte ptr [esi + 0x16]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x2a], cx
                    mov bl, byte ptr [esi + 0x17]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x2c], cx
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x2e], cx
                    add esi, 0x18
                    add edi, 0x30
                    jmp draw_token
                stream_25:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov al, byte ptr [esi + 4]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    mov bl, byte ptr [esi + 5]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 8], cx
                    mov al, byte ptr [esi + 6]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xa], cx
                    mov bl, byte ptr [esi + 7]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0xc], cx
                    mov al, byte ptr [esi + 8]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xe], cx
                    mov bl, byte ptr [esi + 9]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x10], cx
                    mov al, byte ptr [esi + 0xa]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x12], cx
                    mov bl, byte ptr [esi + 0xb]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x14], cx
                    mov al, byte ptr [esi + 0xc]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x16], cx
                    mov bl, byte ptr [esi + 0xd]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x18], cx
                    mov al, byte ptr [esi + 0xe]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1a], cx
                    mov bl, byte ptr [esi + 0xf]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x1c], cx
                    mov al, byte ptr [esi + 0x10]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1e], cx
                    mov bl, byte ptr [esi + 0x11]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x20], cx
                    mov al, byte ptr [esi + 0x12]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x22], cx
                    mov bl, byte ptr [esi + 0x13]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x24], cx
                    mov al, byte ptr [esi + 0x14]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x26], cx
                    mov bl, byte ptr [esi + 0x15]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x28], cx
                    mov al, byte ptr [esi + 0x16]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x2a], cx
                    mov bl, byte ptr [esi + 0x17]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x2c], cx
                    mov al, byte ptr [esi + 0x18]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x2e], cx
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x30], cx
                    add esi, 0x19
                    add edi, 0x32
                    jmp draw_token
                stream_26:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov al, byte ptr [esi + 4]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    mov bl, byte ptr [esi + 5]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 8], cx
                    mov al, byte ptr [esi + 6]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xa], cx
                    mov bl, byte ptr [esi + 7]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0xc], cx
                    mov al, byte ptr [esi + 8]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xe], cx
                    mov bl, byte ptr [esi + 9]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x10], cx
                    mov al, byte ptr [esi + 0xa]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x12], cx
                    mov bl, byte ptr [esi + 0xb]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x14], cx
                    mov al, byte ptr [esi + 0xc]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x16], cx
                    mov bl, byte ptr [esi + 0xd]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x18], cx
                    mov al, byte ptr [esi + 0xe]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1a], cx
                    mov bl, byte ptr [esi + 0xf]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x1c], cx
                    mov al, byte ptr [esi + 0x10]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1e], cx
                    mov bl, byte ptr [esi + 0x11]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x20], cx
                    mov al, byte ptr [esi + 0x12]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x22], cx
                    mov bl, byte ptr [esi + 0x13]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x24], cx
                    mov al, byte ptr [esi + 0x14]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x26], cx
                    mov bl, byte ptr [esi + 0x15]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x28], cx
                    mov al, byte ptr [esi + 0x16]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x2a], cx
                    mov bl, byte ptr [esi + 0x17]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x2c], cx
                    mov al, byte ptr [esi + 0x18]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x2e], cx
                    mov bl, byte ptr [esi + 0x19]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x30], cx
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x32], cx
                    add esi, 0x1a
                    add edi, 0x34
                    jmp draw_token
                stream_27:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov al, byte ptr [esi + 4]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    mov bl, byte ptr [esi + 5]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 8], cx
                    mov al, byte ptr [esi + 6]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xa], cx
                    mov bl, byte ptr [esi + 7]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0xc], cx
                    mov al, byte ptr [esi + 8]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xe], cx
                    mov bl, byte ptr [esi + 9]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x10], cx
                    mov al, byte ptr [esi + 0xa]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x12], cx
                    mov bl, byte ptr [esi + 0xb]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x14], cx
                    mov al, byte ptr [esi + 0xc]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x16], cx
                    mov bl, byte ptr [esi + 0xd]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x18], cx
                    mov al, byte ptr [esi + 0xe]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1a], cx
                    mov bl, byte ptr [esi + 0xf]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x1c], cx
                    mov al, byte ptr [esi + 0x10]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1e], cx
                    mov bl, byte ptr [esi + 0x11]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x20], cx
                    mov al, byte ptr [esi + 0x12]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x22], cx
                    mov bl, byte ptr [esi + 0x13]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x24], cx
                    mov al, byte ptr [esi + 0x14]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x26], cx
                    mov bl, byte ptr [esi + 0x15]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x28], cx
                    mov al, byte ptr [esi + 0x16]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x2a], cx
                    mov bl, byte ptr [esi + 0x17]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x2c], cx
                    mov al, byte ptr [esi + 0x18]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x2e], cx
                    mov bl, byte ptr [esi + 0x19]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x30], cx
                    mov al, byte ptr [esi + 0x1a]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x32], cx
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x34], cx
                    add esi, 0x1b
                    add edi, 0x36
                    jmp draw_token
                stream_28:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov al, byte ptr [esi + 4]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    mov bl, byte ptr [esi + 5]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 8], cx
                    mov al, byte ptr [esi + 6]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xa], cx
                    mov bl, byte ptr [esi + 7]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0xc], cx
                    mov al, byte ptr [esi + 8]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xe], cx
                    mov bl, byte ptr [esi + 9]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x10], cx
                    mov al, byte ptr [esi + 0xa]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x12], cx
                    mov bl, byte ptr [esi + 0xb]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x14], cx
                    mov al, byte ptr [esi + 0xc]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x16], cx
                    mov bl, byte ptr [esi + 0xd]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x18], cx
                    mov al, byte ptr [esi + 0xe]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1a], cx
                    mov bl, byte ptr [esi + 0xf]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x1c], cx
                    mov al, byte ptr [esi + 0x10]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1e], cx
                    mov bl, byte ptr [esi + 0x11]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x20], cx
                    mov al, byte ptr [esi + 0x12]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x22], cx
                    mov bl, byte ptr [esi + 0x13]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x24], cx
                    mov al, byte ptr [esi + 0x14]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x26], cx
                    mov bl, byte ptr [esi + 0x15]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x28], cx
                    mov al, byte ptr [esi + 0x16]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x2a], cx
                    mov bl, byte ptr [esi + 0x17]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x2c], cx
                    mov al, byte ptr [esi + 0x18]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x2e], cx
                    mov bl, byte ptr [esi + 0x19]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x30], cx
                    mov al, byte ptr [esi + 0x1a]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x32], cx
                    mov bl, byte ptr [esi + 0x1b]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x34], cx
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x36], cx
                    add esi, 0x1c
                    add edi, 0x38
                    jmp draw_token
                stream_29:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov al, byte ptr [esi + 4]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    mov bl, byte ptr [esi + 5]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 8], cx
                    mov al, byte ptr [esi + 6]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xa], cx
                    mov bl, byte ptr [esi + 7]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0xc], cx
                    mov al, byte ptr [esi + 8]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xe], cx
                    mov bl, byte ptr [esi + 9]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x10], cx
                    mov al, byte ptr [esi + 0xa]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x12], cx
                    mov bl, byte ptr [esi + 0xb]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x14], cx
                    mov al, byte ptr [esi + 0xc]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x16], cx
                    mov bl, byte ptr [esi + 0xd]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x18], cx
                    mov al, byte ptr [esi + 0xe]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1a], cx
                    mov bl, byte ptr [esi + 0xf]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x1c], cx
                    mov al, byte ptr [esi + 0x10]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1e], cx
                    mov bl, byte ptr [esi + 0x11]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x20], cx
                    mov al, byte ptr [esi + 0x12]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x22], cx
                    mov bl, byte ptr [esi + 0x13]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x24], cx
                    mov al, byte ptr [esi + 0x14]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x26], cx
                    mov bl, byte ptr [esi + 0x15]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x28], cx
                    mov al, byte ptr [esi + 0x16]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x2a], cx
                    mov bl, byte ptr [esi + 0x17]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x2c], cx
                    mov al, byte ptr [esi + 0x18]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x2e], cx
                    mov bl, byte ptr [esi + 0x19]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x30], cx
                    mov al, byte ptr [esi + 0x1a]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x32], cx
                    mov bl, byte ptr [esi + 0x1b]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x34], cx
                    mov al, byte ptr [esi + 0x1c]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x36], cx
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x38], cx
                    add esi, 0x1d
                    add edi, 0x3a
                    jmp draw_token
                stream_30:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov al, byte ptr [esi + 4]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    mov bl, byte ptr [esi + 5]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 8], cx
                    mov al, byte ptr [esi + 6]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xa], cx
                    mov bl, byte ptr [esi + 7]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0xc], cx
                    mov al, byte ptr [esi + 8]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xe], cx
                    mov bl, byte ptr [esi + 9]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x10], cx
                    mov al, byte ptr [esi + 0xa]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x12], cx
                    mov bl, byte ptr [esi + 0xb]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x14], cx
                    mov al, byte ptr [esi + 0xc]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x16], cx
                    mov bl, byte ptr [esi + 0xd]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x18], cx
                    mov al, byte ptr [esi + 0xe]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1a], cx
                    mov bl, byte ptr [esi + 0xf]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x1c], cx
                    mov al, byte ptr [esi + 0x10]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1e], cx
                    mov bl, byte ptr [esi + 0x11]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x20], cx
                    mov al, byte ptr [esi + 0x12]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x22], cx
                    mov bl, byte ptr [esi + 0x13]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x24], cx
                    mov al, byte ptr [esi + 0x14]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x26], cx
                    mov bl, byte ptr [esi + 0x15]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x28], cx
                    mov al, byte ptr [esi + 0x16]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x2a], cx
                    mov bl, byte ptr [esi + 0x17]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x2c], cx
                    mov al, byte ptr [esi + 0x18]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x2e], cx
                    mov bl, byte ptr [esi + 0x19]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x30], cx
                    mov al, byte ptr [esi + 0x1a]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x32], cx
                    mov bl, byte ptr [esi + 0x1b]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x34], cx
                    mov al, byte ptr [esi + 0x1c]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x36], cx
                    mov bl, byte ptr [esi + 0x1d]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x38], cx
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x3a], cx
                    add esi, 0x1e
                    add edi, 0x3c
                    jmp draw_token
                stream_31:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov al, byte ptr [esi + 4]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    mov bl, byte ptr [esi + 5]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 8], cx
                    mov al, byte ptr [esi + 6]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xa], cx
                    mov bl, byte ptr [esi + 7]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0xc], cx
                    mov al, byte ptr [esi + 8]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xe], cx
                    mov bl, byte ptr [esi + 9]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x10], cx
                    mov al, byte ptr [esi + 0xa]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x12], cx
                    mov bl, byte ptr [esi + 0xb]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x14], cx
                    mov al, byte ptr [esi + 0xc]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x16], cx
                    mov bl, byte ptr [esi + 0xd]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x18], cx
                    mov al, byte ptr [esi + 0xe]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1a], cx
                    mov bl, byte ptr [esi + 0xf]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x1c], cx
                    mov al, byte ptr [esi + 0x10]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1e], cx
                    mov bl, byte ptr [esi + 0x11]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x20], cx
                    mov al, byte ptr [esi + 0x12]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x22], cx
                    mov bl, byte ptr [esi + 0x13]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x24], cx
                    mov al, byte ptr [esi + 0x14]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x26], cx
                    mov bl, byte ptr [esi + 0x15]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x28], cx
                    mov al, byte ptr [esi + 0x16]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x2a], cx
                    mov bl, byte ptr [esi + 0x17]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x2c], cx
                    mov al, byte ptr [esi + 0x18]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x2e], cx
                    mov bl, byte ptr [esi + 0x19]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x30], cx
                    mov al, byte ptr [esi + 0x1a]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x32], cx
                    mov bl, byte ptr [esi + 0x1b]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x34], cx
                    mov al, byte ptr [esi + 0x1c]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x36], cx
                    mov bl, byte ptr [esi + 0x1d]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x38], cx
                    mov al, byte ptr [esi + 0x1e]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x3a], cx
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x3c], cx
                    add esi, 0x1f
                    add edi, 0x3e
                    jmp draw_token
                stream_32:
                    mov al, byte ptr [esi]
                    mov bl, byte ptr [esi + 1]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi], cx
                    mov al, byte ptr [esi + 2]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 2], cx
                    mov bl, byte ptr [esi + 3]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 4], cx
                    mov al, byte ptr [esi + 4]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 6], cx
                    mov bl, byte ptr [esi + 5]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 8], cx
                    mov al, byte ptr [esi + 6]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xa], cx
                    mov bl, byte ptr [esi + 7]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0xc], cx
                    mov al, byte ptr [esi + 8]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0xe], cx
                    mov bl, byte ptr [esi + 9]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x10], cx
                    mov al, byte ptr [esi + 0xa]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x12], cx
                    mov bl, byte ptr [esi + 0xb]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x14], cx
                    mov al, byte ptr [esi + 0xc]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x16], cx
                    mov bl, byte ptr [esi + 0xd]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x18], cx
                    mov al, byte ptr [esi + 0xe]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1a], cx
                    mov bl, byte ptr [esi + 0xf]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x1c], cx
                    mov al, byte ptr [esi + 0x10]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x1e], cx
                    mov bl, byte ptr [esi + 0x11]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x20], cx
                    mov al, byte ptr [esi + 0x12]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x22], cx
                    mov bl, byte ptr [esi + 0x13]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x24], cx
                    mov al, byte ptr [esi + 0x14]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x26], cx
                    mov bl, byte ptr [esi + 0x15]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x28], cx
                    mov al, byte ptr [esi + 0x16]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x2a], cx
                    mov bl, byte ptr [esi + 0x17]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x2c], cx
                    mov al, byte ptr [esi + 0x18]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x2e], cx
                    mov bl, byte ptr [esi + 0x19]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x30], cx
                    mov al, byte ptr [esi + 0x1a]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x32], cx
                    mov bl, byte ptr [esi + 0x1b]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x34], cx
                    mov al, byte ptr [esi + 0x1c]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x36], cx
                    mov bl, byte ptr [esi + 0x1d]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x38], cx
                    mov al, byte ptr [esi + 0x1e]
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x3a], cx
                    mov bl, byte ptr [esi + 0x1f]
                    mov cx, word ptr [edx + eax*2]
                    mov word ptr [edi + 0x3c], cx
                    mov cx, word ptr [edx + ebx*2]
                    mov word ptr [edi + 0x3e], cx
                    add esi, 0x20
                    add edi, 0x40
                    jmp draw_token
                repeat_1:
                    mov word ptr [edi], ax
                    add edi, 2
                    jmp draw_token
                repeat_2:
                    mov dword ptr [edi], eax
                    add edi, 4
                    jmp draw_token
                repeat_3:
                    mov dword ptr [edi], eax
                    mov word ptr [edi + 4], ax
                    add edi, 6
                    jmp draw_token
                repeat_4:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    add edi, 8
                    jmp draw_token
                repeat_5:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    mov word ptr [edi + 8], ax
                    add edi, 0xa
                    jmp draw_token
                repeat_6:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    mov dword ptr [edi + 8], eax
                    add edi, 0xc
                    jmp draw_token
                repeat_7:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    mov dword ptr [edi + 8], eax
                    mov word ptr [edi + 0xc], ax
                    add edi, 0xe
                    jmp draw_token
                repeat_8:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    mov dword ptr [edi + 8], eax
                    mov dword ptr [edi + 0xc], eax
                    add edi, 0x10
                    jmp draw_token
                repeat_9:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    mov dword ptr [edi + 8], eax
                    mov dword ptr [edi + 0xc], eax
                    mov word ptr [edi + 0x10], ax
                    add edi, 0x12
                    jmp draw_token
                repeat_10:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    mov dword ptr [edi + 8], eax
                    mov dword ptr [edi + 0xc], eax
                    mov dword ptr [edi + 0x10], eax
                    add edi, 0x14
                    jmp draw_token
                repeat_11:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    mov dword ptr [edi + 8], eax
                    mov dword ptr [edi + 0xc], eax
                    mov dword ptr [edi + 0x10], eax
                    mov word ptr [edi + 0x14], ax
                    add edi, 0x16
                    jmp draw_token
                repeat_12:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    mov dword ptr [edi + 8], eax
                    mov dword ptr [edi + 0xc], eax
                    mov dword ptr [edi + 0x10], eax
                    mov dword ptr [edi + 0x14], eax
                    add edi, 0x18
                    jmp draw_token
                repeat_13:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    mov dword ptr [edi + 8], eax
                    mov dword ptr [edi + 0xc], eax
                    mov dword ptr [edi + 0x10], eax
                    mov dword ptr [edi + 0x14], eax
                    mov word ptr [edi + 0x18], ax
                    add edi, 0x1a
                    jmp draw_token
                repeat_14:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    mov dword ptr [edi + 8], eax
                    mov dword ptr [edi + 0xc], eax
                    mov dword ptr [edi + 0x10], eax
                    mov dword ptr [edi + 0x14], eax
                    mov dword ptr [edi + 0x18], eax
                    add edi, 0x1c
                    jmp draw_token
                repeat_15:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    mov dword ptr [edi + 8], eax
                    mov dword ptr [edi + 0xc], eax
                    mov dword ptr [edi + 0x10], eax
                    mov dword ptr [edi + 0x14], eax
                    mov dword ptr [edi + 0x18], eax
                    mov word ptr [edi + 0x1c], ax
                    add edi, 0x1e
                    jmp draw_token
                repeat_16:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    mov dword ptr [edi + 8], eax
                    mov dword ptr [edi + 0xc], eax
                    mov dword ptr [edi + 0x10], eax
                    mov dword ptr [edi + 0x14], eax
                    mov dword ptr [edi + 0x18], eax
                    mov dword ptr [edi + 0x1c], eax
                    add edi, 0x20
                    jmp draw_token
                repeat_17:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    mov dword ptr [edi + 8], eax
                    mov dword ptr [edi + 0xc], eax
                    mov dword ptr [edi + 0x10], eax
                    mov dword ptr [edi + 0x14], eax
                    mov dword ptr [edi + 0x18], eax
                    mov dword ptr [edi + 0x1c], eax
                    mov word ptr [edi + 0x20], ax
                    add edi, 0x22
                    jmp draw_token
                repeat_18:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    mov dword ptr [edi + 8], eax
                    mov dword ptr [edi + 0xc], eax
                    mov dword ptr [edi + 0x10], eax
                    mov dword ptr [edi + 0x14], eax
                    mov dword ptr [edi + 0x18], eax
                    mov dword ptr [edi + 0x1c], eax
                    mov dword ptr [edi + 0x20], eax
                    add edi, 0x24
                    jmp draw_token
                repeat_19:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    mov dword ptr [edi + 8], eax
                    mov dword ptr [edi + 0xc], eax
                    mov dword ptr [edi + 0x10], eax
                    mov dword ptr [edi + 0x14], eax
                    mov dword ptr [edi + 0x18], eax
                    mov dword ptr [edi + 0x1c], eax
                    mov dword ptr [edi + 0x20], eax
                    mov word ptr [edi + 0x24], ax
                    add edi, 0x26
                    jmp draw_token
                repeat_20:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    mov dword ptr [edi + 8], eax
                    mov dword ptr [edi + 0xc], eax
                    mov dword ptr [edi + 0x10], eax
                    mov dword ptr [edi + 0x14], eax
                    mov dword ptr [edi + 0x18], eax
                    mov dword ptr [edi + 0x1c], eax
                    mov dword ptr [edi + 0x20], eax
                    mov dword ptr [edi + 0x24], eax
                    add edi, 0x28
                    jmp draw_token
                repeat_21:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    mov dword ptr [edi + 8], eax
                    mov dword ptr [edi + 0xc], eax
                    mov dword ptr [edi + 0x10], eax
                    mov dword ptr [edi + 0x14], eax
                    mov dword ptr [edi + 0x18], eax
                    mov dword ptr [edi + 0x1c], eax
                    mov dword ptr [edi + 0x20], eax
                    mov dword ptr [edi + 0x24], eax
                    mov word ptr [edi + 0x28], ax
                    add edi, 0x2a
                    jmp draw_token
                repeat_22:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    mov dword ptr [edi + 8], eax
                    mov dword ptr [edi + 0xc], eax
                    mov dword ptr [edi + 0x10], eax
                    mov dword ptr [edi + 0x14], eax
                    mov dword ptr [edi + 0x18], eax
                    mov dword ptr [edi + 0x1c], eax
                    mov dword ptr [edi + 0x20], eax
                    mov dword ptr [edi + 0x24], eax
                    mov dword ptr [edi + 0x28], eax
                    add edi, 0x2c
                    jmp draw_token
                repeat_23:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    mov dword ptr [edi + 8], eax
                    mov dword ptr [edi + 0xc], eax
                    mov dword ptr [edi + 0x10], eax
                    mov dword ptr [edi + 0x14], eax
                    mov dword ptr [edi + 0x18], eax
                    mov dword ptr [edi + 0x1c], eax
                    mov dword ptr [edi + 0x20], eax
                    mov dword ptr [edi + 0x24], eax
                    mov dword ptr [edi + 0x28], eax
                    mov word ptr [edi + 0x2c], ax
                    add edi, 0x2e
                    jmp draw_token
                repeat_24:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    mov dword ptr [edi + 8], eax
                    mov dword ptr [edi + 0xc], eax
                    mov dword ptr [edi + 0x10], eax
                    mov dword ptr [edi + 0x14], eax
                    mov dword ptr [edi + 0x18], eax
                    mov dword ptr [edi + 0x1c], eax
                    mov dword ptr [edi + 0x20], eax
                    mov dword ptr [edi + 0x24], eax
                    mov dword ptr [edi + 0x28], eax
                    mov dword ptr [edi + 0x2c], eax
                    add edi, 0x30
                    jmp draw_token
                repeat_25:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    mov dword ptr [edi + 8], eax
                    mov dword ptr [edi + 0xc], eax
                    mov dword ptr [edi + 0x10], eax
                    mov dword ptr [edi + 0x14], eax
                    mov dword ptr [edi + 0x18], eax
                    mov dword ptr [edi + 0x1c], eax
                    mov dword ptr [edi + 0x20], eax
                    mov dword ptr [edi + 0x24], eax
                    mov dword ptr [edi + 0x28], eax
                    mov dword ptr [edi + 0x2c], eax
                    mov word ptr [edi + 0x30], ax
                    add edi, 0x32
                    jmp draw_token
                repeat_26:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    mov dword ptr [edi + 8], eax
                    mov dword ptr [edi + 0xc], eax
                    mov dword ptr [edi + 0x10], eax
                    mov dword ptr [edi + 0x14], eax
                    mov dword ptr [edi + 0x18], eax
                    mov dword ptr [edi + 0x1c], eax
                    mov dword ptr [edi + 0x20], eax
                    mov dword ptr [edi + 0x24], eax
                    mov dword ptr [edi + 0x28], eax
                    mov dword ptr [edi + 0x2c], eax
                    mov dword ptr [edi + 0x30], eax
                    add edi, 0x34
                    jmp draw_token
                repeat_27:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    mov dword ptr [edi + 8], eax
                    mov dword ptr [edi + 0xc], eax
                    mov dword ptr [edi + 0x10], eax
                    mov dword ptr [edi + 0x14], eax
                    mov dword ptr [edi + 0x18], eax
                    mov dword ptr [edi + 0x1c], eax
                    mov dword ptr [edi + 0x20], eax
                    mov dword ptr [edi + 0x24], eax
                    mov dword ptr [edi + 0x28], eax
                    mov dword ptr [edi + 0x2c], eax
                    mov dword ptr [edi + 0x30], eax
                    mov word ptr [edi + 0x34], ax
                    add edi, 0x36
                    jmp draw_token
                repeat_28:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    mov dword ptr [edi + 8], eax
                    mov dword ptr [edi + 0xc], eax
                    mov dword ptr [edi + 0x10], eax
                    mov dword ptr [edi + 0x14], eax
                    mov dword ptr [edi + 0x18], eax
                    mov dword ptr [edi + 0x1c], eax
                    mov dword ptr [edi + 0x20], eax
                    mov dword ptr [edi + 0x24], eax
                    mov dword ptr [edi + 0x28], eax
                    mov dword ptr [edi + 0x2c], eax
                    mov dword ptr [edi + 0x30], eax
                    mov dword ptr [edi + 0x34], eax
                    add edi, 0x38
                    jmp draw_token
                repeat_29:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    mov dword ptr [edi + 8], eax
                    mov dword ptr [edi + 0xc], eax
                    mov dword ptr [edi + 0x10], eax
                    mov dword ptr [edi + 0x14], eax
                    mov dword ptr [edi + 0x18], eax
                    mov dword ptr [edi + 0x1c], eax
                    mov dword ptr [edi + 0x20], eax
                    mov dword ptr [edi + 0x24], eax
                    mov dword ptr [edi + 0x28], eax
                    mov dword ptr [edi + 0x2c], eax
                    mov dword ptr [edi + 0x30], eax
                    mov dword ptr [edi + 0x34], eax
                    mov word ptr [edi + 0x38], ax
                    add edi, 0x3a
                    jmp draw_token
                repeat_30:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    mov dword ptr [edi + 8], eax
                    mov dword ptr [edi + 0xc], eax
                    mov dword ptr [edi + 0x10], eax
                    mov dword ptr [edi + 0x14], eax
                    mov dword ptr [edi + 0x18], eax
                    mov dword ptr [edi + 0x1c], eax
                    mov dword ptr [edi + 0x20], eax
                    mov dword ptr [edi + 0x24], eax
                    mov dword ptr [edi + 0x28], eax
                    mov dword ptr [edi + 0x2c], eax
                    mov dword ptr [edi + 0x30], eax
                    mov dword ptr [edi + 0x34], eax
                    mov dword ptr [edi + 0x38], eax
                    add edi, 0x3c
                    jmp draw_token
                repeat_31:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    mov dword ptr [edi + 8], eax
                    mov dword ptr [edi + 0xc], eax
                    mov dword ptr [edi + 0x10], eax
                    mov dword ptr [edi + 0x14], eax
                    mov dword ptr [edi + 0x18], eax
                    mov dword ptr [edi + 0x1c], eax
                    mov dword ptr [edi + 0x20], eax
                    mov dword ptr [edi + 0x24], eax
                    mov dword ptr [edi + 0x28], eax
                    mov dword ptr [edi + 0x2c], eax
                    mov dword ptr [edi + 0x30], eax
                    mov dword ptr [edi + 0x34], eax
                    mov dword ptr [edi + 0x38], eax
                    mov word ptr [edi + 0x3c], ax
                    add edi, 0x3e
                    jmp draw_token
                repeat_32:
                    mov dword ptr [edi], eax
                    mov dword ptr [edi + 4], eax
                    mov dword ptr [edi + 8], eax
                    mov dword ptr [edi + 0xc], eax
                    mov dword ptr [edi + 0x10], eax
                    mov dword ptr [edi + 0x14], eax
                    mov dword ptr [edi + 0x18], eax
                    mov dword ptr [edi + 0x1c], eax
                    mov dword ptr [edi + 0x20], eax
                    mov dword ptr [edi + 0x24], eax
                    mov dword ptr [edi + 0x28], eax
                    mov dword ptr [edi + 0x2c], eax
                    mov dword ptr [edi + 0x30], eax
                    mov dword ptr [edi + 0x34], eax
                    mov dword ptr [edi + 0x38], eax
                    mov dword ptr [edi + 0x3c], eax
                    add edi, 0x40
                    jmp draw_token
                init_handlers:
                    mov edi, repeatHandlers
                    mov eax, offset repeat_1
                    mov dword ptr [edi], eax
                    mov eax, offset repeat_2
                    mov dword ptr [edi + 4], eax
                    mov eax, offset repeat_3
                    mov dword ptr [edi + 8], eax
                    mov eax, offset repeat_4
                    mov dword ptr [edi + 0xc], eax
                    mov eax, offset repeat_5
                    mov dword ptr [edi + 0x10], eax
                    mov eax, offset repeat_6
                    mov dword ptr [edi + 0x14], eax
                    mov eax, offset repeat_7
                    mov dword ptr [edi + 0x18], eax
                    mov eax, offset repeat_8
                    mov dword ptr [edi + 0x1c], eax
                    mov eax, offset repeat_9
                    mov dword ptr [edi + 0x20], eax
                    mov eax, offset repeat_10
                    mov dword ptr [edi + 0x24], eax
                    mov eax, offset repeat_11
                    mov dword ptr [edi + 0x28], eax
                    mov eax, offset repeat_12
                    mov dword ptr [edi + 0x2c], eax
                    mov eax, offset repeat_13
                    mov dword ptr [edi + 0x30], eax
                    mov eax, offset repeat_14
                    mov dword ptr [edi + 0x34], eax
                    mov eax, offset repeat_15
                    mov dword ptr [edi + 0x38], eax
                    mov eax, offset repeat_16
                    mov dword ptr [edi + 0x3c], eax
                    mov eax, offset repeat_17
                    mov dword ptr [edi + 0x40], eax
                    mov eax, offset repeat_18
                    mov dword ptr [edi + 0x44], eax
                    mov eax, offset repeat_19
                    mov dword ptr [edi + 0x48], eax
                    mov eax, offset repeat_20
                    mov dword ptr [edi + 0x4c], eax
                    mov eax, offset repeat_21
                    mov dword ptr [edi + 0x50], eax
                    mov eax, offset repeat_22
                    mov dword ptr [edi + 0x54], eax
                    mov eax, offset repeat_23
                    mov dword ptr [edi + 0x58], eax
                    mov eax, offset repeat_24
                    mov dword ptr [edi + 0x5c], eax
                    mov eax, offset repeat_25
                    mov dword ptr [edi + 0x60], eax
                    mov eax, offset repeat_26
                    mov dword ptr [edi + 0x64], eax
                    mov eax, offset repeat_27
                    mov dword ptr [edi + 0x68], eax
                    mov eax, offset repeat_28
                    mov dword ptr [edi + 0x6c], eax
                    mov eax, offset repeat_29
                    mov dword ptr [edi + 0x70], eax
                    mov eax, offset repeat_30
                    mov dword ptr [edi + 0x74], eax
                    mov eax, offset repeat_31
                    mov dword ptr [edi + 0x78], eax
                    mov eax, offset repeat_32
                    mov dword ptr [edi + 0x7c], eax
                    mov edi, streamLabels
                    mov eax, offset stream_1
                    mov dword ptr [edi], eax
                    mov eax, offset stream_2
                    mov dword ptr [edi + 4], eax
                    mov eax, offset stream_3
                    mov dword ptr [edi + 8], eax
                    mov eax, offset stream_4
                    mov dword ptr [edi + 0xc], eax
                    mov eax, offset stream_5
                    mov dword ptr [edi + 0x10], eax
                    mov eax, offset stream_6
                    mov dword ptr [edi + 0x14], eax
                    mov eax, offset stream_7
                    mov dword ptr [edi + 0x18], eax
                    mov eax, offset stream_8
                    mov dword ptr [edi + 0x1c], eax
                    mov eax, offset stream_9
                    mov dword ptr [edi + 0x20], eax
                    mov eax, offset stream_10
                    mov dword ptr [edi + 0x24], eax
                    mov eax, offset stream_11
                    mov dword ptr [edi + 0x28], eax
                    mov eax, offset stream_12
                    mov dword ptr [edi + 0x2c], eax
                    mov eax, offset stream_13
                    mov dword ptr [edi + 0x30], eax
                    mov eax, offset stream_14
                    mov dword ptr [edi + 0x34], eax
                    mov eax, offset stream_15
                    mov dword ptr [edi + 0x38], eax
                    mov eax, offset stream_16
                    mov dword ptr [edi + 0x3c], eax
                    mov eax, offset stream_17
                    mov dword ptr [edi + 0x40], eax
                    mov eax, offset stream_18
                    mov dword ptr [edi + 0x44], eax
                    mov eax, offset stream_19
                    mov dword ptr [edi + 0x48], eax
                    mov eax, offset stream_20
                    mov dword ptr [edi + 0x4c], eax
                    mov eax, offset stream_21
                    mov dword ptr [edi + 0x50], eax
                    mov eax, offset stream_22
                    mov dword ptr [edi + 0x54], eax
                    mov eax, offset stream_23
                    mov dword ptr [edi + 0x58], eax
                    mov eax, offset stream_24
                    mov dword ptr [edi + 0x5c], eax
                    mov eax, offset stream_25
                    mov dword ptr [edi + 0x60], eax
                    mov eax, offset stream_26
                    mov dword ptr [edi + 0x64], eax
                    mov eax, offset stream_27
                    mov dword ptr [edi + 0x68], eax
                    mov eax, offset stream_28
                    mov dword ptr [edi + 0x6c], eax
                    mov eax, offset stream_29
                    mov dword ptr [edi + 0x70], eax
                    mov eax, offset stream_30
                    mov dword ptr [edi + 0x74], eax
                    mov eax, offset stream_31
                    mov dword ptr [edi + 0x78], eax
                    mov eax, offset stream_32
                    mov dword ptr [edi + 0x7c], eax
                    jmp handlers_ready
                done:
                }
                // clang-format on
            } else {
                int column;
                // The zoomed-out loops draw only even columns
                int const startColumnParity = xPosition & 1;
                DAT_TextureRenderCoreObject.currentRenderSurface = DAT_WindowAndDirectDraw.surfacePointer_mapGame;
                rowJump = 4056 * 2;
                rowPitch = 4056 * 2;
                heightBegin = this->mapGameSurfaceHeightRange.start;
                if (yPosition + height > this->mapGameSurfaceHeightRange.end) {
                    height -= (yPosition + height - this->mapGameSurfaceHeightRange.end);
                    if (height <= 0) {
                        return;
                    }
                }
                // clang-format off
                __asm {
                    mov esi, imageAddress
                    mov edi, DAT_TextureRenderCoreObject.currentRenderSurface
                    mov eax, xPosition
                    cmp eax, 0
                    jl done_zoomed
                    and eax, 0xfffffffe
                    add edi, eax
                    mov eax, yPosition
                    mov ebx, heightBegin
                    cmp eax, ebx
                    jge add_y_offset_zoomed
                    sub ebx, eax
                    mov eax, ebx
                    cmp height, eax
                    jle done_zoomed
                    sub height, eax
                skip_token_zoomed:
                    mov ecx, 0
                    mov bl, byte ptr [esi]
                    mov cl, byte ptr [esi]
                    and bl, TT_TGX_PIXEL_HEADER
                    and cl, TT_TGX_PIXEL_LENGTH
                    add esi, 1
                    cmp bl, TT_TRANSPARENT_PIXELS
                    je skip_token_zoomed
                    cmp bl, TT_STREAM_OF_PIXELS
                    je skip_stream_zoomed
                    cmp bl, TT_REPEATING_PIXELS
                    je skip_repeating_zoomed
                    jmp skip_newline_zoomed
                skip_stream_zoomed:
                    add ecx, 1
                    add esi, ecx
                    jmp skip_token_zoomed
                skip_repeating_zoomed:
                    add esi, 1
                    jmp skip_token_zoomed
                skip_newline_zoomed:
                    sub eax, 1
                    cmp eax, 0
                    jg skip_token_zoomed
                    mov eax, heightBegin
                add_y_offset_zoomed:
                    mov edx, rowPitch
                    mov ecx, eax
                    shr eax, 1
                    mul edx
                    add edi, eax
                    mov edx, playerPalette
                draw_row_zoomed:
                    mov ebx, startColumnParity
                    mov column, ebx
                    push edi
                draw_token_zoomed:
                    mov ecx, 0
                    mov al, byte ptr [esi]
                    mov cl, byte ptr [esi]
                    and al, TT_TGX_PIXEL_HEADER
                    and cl, TT_TGX_PIXEL_LENGTH
                    add esi, 1
                    cmp al, TT_TRANSPARENT_PIXELS
                    je transparent_zoomed
                    cmp al, TT_STREAM_OF_PIXELS
                    je stream_zoomed
                    cmp al, TT_REPEATING_PIXELS
                    je repeating_zoomed
                    pop edi
                    add edi, rowJump
                    sub height, 1
                    cmp height, 0
                    jle done_zoomed
                skip_row_token_zoomed:
                    mov ecx, 0
                    mov bl, byte ptr [esi]
                    mov cl, byte ptr [esi]
                    and bl, TT_TGX_PIXEL_HEADER
                    and cl, TT_TGX_PIXEL_LENGTH
                    add esi, 1
                    cmp bl, TT_TRANSPARENT_PIXELS
                    je skip_row_token_zoomed
                    cmp bl, TT_STREAM_OF_PIXELS
                    je skip_row_stream_zoomed
                    cmp bl, TT_REPEATING_PIXELS
                    je skip_row_repeating_zoomed
                    jmp skip_row_newline_zoomed
                skip_row_stream_zoomed:
                    add ecx, 1
                    add esi, ecx
                    jmp skip_row_token_zoomed
                skip_row_repeating_zoomed:
                    add esi, 1
                    jmp skip_row_token_zoomed
                skip_row_newline_zoomed:
                    sub height, 1
                    cmp height, 0
                    jg draw_row_zoomed
                    jmp done_zoomed
                transparent_zoomed:
                    add ecx, 1
                    add column, ecx
                    jmp draw_token_zoomed
                repeating_zoomed:
                    mov ebx, 0
                    mov eax, 0
                    mov bl, byte ptr [esi]
                    mov ax, word ptr [edx + ebx*2]
                    add esi, 1
                    add ecx, 1
                    mov ebx, column
                    add column, ecx
                repeat_pixel_zoomed:
                    test ebx, 1
                    jne repeat_next_zoomed
                    mov word ptr [edi + ebx], ax
                repeat_next_zoomed:
                    add ebx, 1
                    sub ecx, 1
                    jne repeat_pixel_zoomed
                    jmp draw_token_zoomed
                stream_zoomed:
                    mov eax, 0
                    add ecx, 1
                    mov ebx, column
                    add column, ecx
                stream_pixel_zoomed:
                    test ebx, 1
                    jne stream_next_zoomed
                    mov ax, 0
                    mov al, byte ptr [esi]
                    mov ax, word ptr [edx + eax*2]
                    mov word ptr [edi + ebx], ax
                stream_next_zoomed:
                    add esi, 1
                    add ebx, 1
                    sub ecx, 1
                    jne stream_pixel_zoomed
                    jmp draw_token_zoomed
                done_zoomed:
                }
                // clang-format on
            }
        }

    }
}
}
