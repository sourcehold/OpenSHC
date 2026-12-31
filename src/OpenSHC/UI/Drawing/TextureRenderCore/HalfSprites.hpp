/**
  HAND WRITTEN - not generated. Not in the original: only for builds with OPENSHC_PERFORMANCE.

  path: 'OpenSHC/UI/Drawing/TextureRenderCore/HalfSprites.hpp'

  Zoomed out, the original draws every other row and column of a sprite. To find them it reads the whole image each
  time, and most of the time goes into waiting for that memory. Here a sprite is reduced to these rows and columns when
  it is first drawn zoomed out, and drawn from that copy afterwards. The pixels on the screen are the same.

  Only the images of the .gm1 files are kept, which never change after the game has loaded them. Whatever has no copy is
  left to the original's loop.

  include in: renderFunctionResponsibleForManyGameObjects.cpp, renderUnitAnimation.cpp
*/

#pragma once

#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

#include <emmintrin.h>

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // A sprite is a list of runs: a token byte with the type in its top three bits and the length minus one in the
        // other five, then the run's pixels. Every type but the first three ends the row.
        enum { RUN_PIXELS = 0x00, RUN_GAP = 0x20, RUN_REPEAT = 0x40, RUN_END_OF_ROW = 0x60, RUN_LENGTH = 0x1f };

        // Sprites whose pixels are colours
        struct ColourPixels {
            typedef ushort Pixel;

            __forceinline void copy(ushort* target, Pixel const* source, int count) const
            {
                for (; count >= 8; count -= 8, source += 8, target += 8) {
                    _mm_storeu_si128((__m128i*)target, _mm_loadu_si128((__m128i const*)source));
                }
                for (; count > 0; --count) {
                    *target++ = *source++;
                }
            }
        };

        // Sprites whose pixels are places in a player's palette
        struct PalettePixels {
            typedef byte Pixel;

            ushort const* palette;

            __forceinline void copy(ushort* target, Pixel const* source, int count) const
            {
                ushort const* const colours = this->palette;
                for (; count > 0; --count) {
                    *target++ = colours[*source++];
                }
            }
        };

        template <class Pixels> class HalfSprites {
            typedef typename Pixels::Pixel Pixel;
            enum { SLOTS = 1 << 16, MAX_SPRITES = SLOTS / 2, MAX_COLUMNS = 512 };
            enum { MEMORY = 48 << 20, MEMORY_STEP = 1 << 20 };
            // a row takes at most a token for every pixel and one at the end
            enum { MAX_ROW_BYTES = MAX_COLUMNS * (sizeof(Pixel) + 1) + 1 };

            struct Slot {
                uint key; // the image's offset and whether its first column is odd; 0 for an empty slot
                byte const* rows; // NULL if there is no copy
                int height; // rows of the image that were read
            };

            Slot slots[SLOTS];
            int count;
            byte* memory;
            int used;
            int committed;

            static HalfSprites sprites;

            // Reads a row of the image into the columns that are drawn. Returns the next row, or NULL if it is too
            // wide.
            static byte const* readRow(byte const* source, int column, Pixel* pixels, bool* isDrawn, int* columns)
            {
                memset(isDrawn, 0, MAX_COLUMNS * sizeof(bool));
                for (;;) {
                    uint const token = *source++;
                    if (token >= RUN_END_OF_ROW) {
                        *columns = (column + 1) / 2;
                        return source;
                    }
                    int const length = (token & RUN_LENGTH) + 1;
                    if (column + length > MAX_COLUMNS * 2) {
                        return NULL;
                    }
                    if (token >= RUN_GAP && token < RUN_REPEAT) {
                        column += length;
                        continue;
                    }
                    int const step = token < RUN_GAP ? sizeof(Pixel) : 0;
                    for (int i = 0; i < length; ++i, ++column) {
                        if (column % 2 == 0) {
                            pixels[column / 2] = *(Pixel const*)(source + i * step);
                            isDrawn[column / 2] = true;
                        }
                    }
                    source += token < RUN_GAP ? length * sizeof(Pixel) : sizeof(Pixel);
                }
            }

            static byte* writeRow(byte* out, Pixel const* pixels, bool const* isDrawn, int columns)
            {
                while (columns > 0 && !isDrawn[columns - 1]) {
                    --columns;
                }
                for (int column = 0; column < columns;) {
                    int length = 1;
                    while (length <= RUN_LENGTH && column + length < columns
                        && isDrawn[column + length] == isDrawn[column]) {
                        ++length;
                    }
                    *out++ = (byte)((isDrawn[column] ? RUN_PIXELS : RUN_GAP) | (length - 1));
                    if (isDrawn[column]) {
                        memcpy(out, pixels + column, length * sizeof(Pixel));
                        out += length * sizeof(Pixel);
                    }
                    column += length;
                }
                *out++ = RUN_END_OF_ROW;
                return out;
            }

            // Makes sure that the next row fits
            bool hasRoomForRow()
            {
                if (this->memory == NULL) {
                    this->memory = (byte*)VirtualAlloc(NULL, MEMORY, MEM_RESERVE, PAGE_READWRITE);
                }
                if (this->memory == NULL || this->used + MAX_ROW_BYTES > MEMORY) {
                    return false;
                }
                if (this->used + MAX_ROW_BYTES > this->committed) {
                    if (VirtualAlloc(this->memory + this->committed, MEMORY_STEP, MEM_COMMIT, PAGE_READWRITE) == NULL) {
                        return false;
                    }
                    this->committed += MEMORY_STEP;
                }
                return true;
            }

            byte const* reduce(byte const* image, int height, int firstColumn)
            {
                static Pixel pixels[MAX_COLUMNS];
                static bool isDrawn[MAX_COLUMNS];
                int const start = this->used;
                for (int row = 0; row < height; ++row) {
                    int columns;
                    image = this->hasRoomForRow() ? readRow(image, firstColumn, pixels, isDrawn, &columns) : NULL;
                    if (image == NULL) {
                        this->used = start;
                        return NULL;
                    }
                    if (row % 2 == 0) {
                        this->used = writeRow(this->memory + this->used, pixels, isDrawn, columns) - this->memory;
                    }
                }
                return this->memory + start;
            }

            byte const* find(byte const* image, uint offset, int height, int firstColumn)
            {
                uint const key = offset * 2 + firstColumn + 2;
                uint index = (key * 0x9E3779B1u) >> 16;
                while (this->slots[index].key != key) {
                    if (this->slots[index].key == 0) {
                        if (this->count >= MAX_SPRITES) {
                            return NULL;
                        }
                        ++this->count;
                        this->slots[index].key = key;
                        break;
                    }
                    index = (index + 1) % SLOTS;
                }
                Slot& slot = this->slots[index];
                // some units are drawn without their feet, that is with fewer rows
                if (slot.height < height) {
                    slot.rows = this->reduce(image, height, firstColumn);
                    slot.height = height;
                }
                return slot.rows;
            }

        public:
            // Draws an image on the map zoomed out. firstColumn is 1 if its first column is an odd one, which is not
            // drawn. Returns false if the original's loop has to do it.
            static bool draw(Pixels const& pixels, byte const* image, int x, int y, int height, int firstColumn)
            {
                uint const offset = image - DAT_TextureRenderCoreObject.gmProcessedImageData;
                if (offset >= (uint)DAT_TextureRenderCoreObject.gmProcessedImageDataBufferSize_0x74 || x < 0
                    || height <= 0) {
                    return false;
                }
                int const top = DAT_TextureRenderCoreObject.mapGameSurfaceHeightRange.start;
                int const hiddenRows = y < top ? top - y : 0;
                // the first visible row is always drawn, so with an odd one it is the other rows' turn
                if (hiddenRows % 2 != 0) {
                    return false;
                }
                byte const* source = sprites.find(image, offset, height, firstColumn);
                if (source == NULL) {
                    return false;
                }
                int const bottom = min(y + height, DAT_TextureRenderCoreObject.mapGameSurfaceHeightRange.end);
                y += hiddenRows;
                int rows = (bottom - y + 1) / 2;
                for (int row = 0; row < hiddenRows / 2 && rows > 0; ++row) {
                    uint token;
                    do {
                        token = *source++;
                        if (token < RUN_GAP) {
                            source += (token + 1) * sizeof(Pixel);
                        }
                    } while (token < RUN_END_OF_ROW);
                }
                ushort* target = DAT_WindowAndDirectDraw.surfacePointer_mapGame + (y >> 1) * 4056 + (x >> 1);
                for (; bottom > y && rows > 0; --rows, target += 4056) {
                    ushort* run = target;
                    for (;;) {
                        uint const token = *source++;
                        if (token >= RUN_END_OF_ROW) {
                            break;
                        }
                        int const length = (token & RUN_LENGTH) + 1;
                        if (token < RUN_GAP) {
                            pixels.copy(run, (Pixel const*)source, length);
                            source += length * sizeof(Pixel);
                        }
                        run += length;
                    }
                }
                return true;
            }
        };

        // all zero at the start of the game
        template <class Pixels> __declspec(selectany) HalfSprites<Pixels> HalfSprites<Pixels>::sprites;

    }
}
}
