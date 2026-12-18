#include "../Unknown27CampaignUnk.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_ARRAY_00ec0840.hpp"
#include "OpenSHC/Globals/DAT_ARRAY_00ed26d0.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/INT_00ed3110.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x004D6F60
        void Unknown27CampaignUnk::ParseCampaignMapHotspotBitmap()
        {
            // "gfx8\\campaign_map_england_hotspots.bmp", "rb"
            BOOL topDown = FALSE;
            FILE* const file = MACRO_CALL(OS_Func::_fopen)(s_gfx8_campaign_map_england_hotspo_005aaf4c, s_rb_005a4e18);
            INT_00ed3110::instance = 1;
            for (int line = 0; line < countof(DAT_ARRAY_00ec0840::instance); ++line) {
                DAT_ARRAY_00ec0840::instance[line].count = 0;
            }
            for (int marker = 1; marker < countof(DAT_ARRAY_00ed26d0::instance); ++marker) {
                DAT_ARRAY_00ed26d0::instance[marker].x = 64;
                DAT_ARRAY_00ed26d0::instance[marker].y = 64;
            }
            if (file == NULL) {
                return;
            }
            BITMAPINFOHEADER* const info
                = (BITMAPINFOHEADER*)MACRO_CALL(OS_Func::_malloc)(sizeof(BITMAPINFOHEADER) + 256 * sizeof(RGBQUAD));
            if (info == NULL) {
                MACRO_CALL(OS_Func::_fclose)(file);
                return;
            }
            MACRO_CALL(OS_Func::_fseek)(file, sizeof(BITMAPFILEHEADER), FILE_BEGIN);
            if (MACRO_CALL(OS_Func::_fread)(info, 1, sizeof(BITMAPINFOHEADER) + 256 * sizeof(RGBQUAD), file)
                != sizeof(BITMAPINFOHEADER) + 256 * sizeof(RGBQUAD)) {
                MACRO_CALL(OS_Func::_fclose)(file);
                MACRO_CALL(OS_Func::_free_base)(info);
                return;
            }
            int height = info->biHeight;
            int const width = info->biWidth;
            if (height < 0) {
                height = -height;
                topDown = TRUE;
            }
            // only an 800 x 600 picture is read, one byte per pixel
            if (width == 800 && height == 600) {
                long pixelOffset;
                MACRO_CALL(OS_Func::_fseek)(file, offsetof(BITMAPFILEHEADER, bfOffBits), FILE_BEGIN);
                MACRO_CALL(OS_Func::_fread)(&pixelOffset, sizeof(pixelOffset), 1, file);
                MACRO_CALL(OS_Func::_fseek)(file, pixelOffset, FILE_BEGIN);
                // The rows go into the image buffer top row first.
                if (!topDown) {
                    for (int line = 0; line < 600; ++line) {
                        MACRO_CALL(OS_Func::_fseek)(file, pixelOffset + (599 - line) * 800, FILE_BEGIN);
                        MACRO_CALL(OS_Func::_fread)(
                            (byte*)DAT_TextureRenderCoreObject::instance.gmAndGfxImageDataBuffer + line * 800, 800, 1,
                            file);
                    }
                } else {
                    for (int line = 0; line < 600; ++line) {
                        MACRO_CALL(OS_Func::_fseek)(file, pixelOffset + line * 800, FILE_BEGIN);
                        MACRO_CALL(OS_Func::_fread)(
                            (byte*)DAT_TextureRenderCoreObject::instance.gmAndGfxImageDataBuffer + line * 800, 800, 1,
                            file);
                    }
                }
                // Colours 21 to 40 are hotspot runs (type 40 - colour), colours 1 to 20 mark a point.
                for (int row = 0; row < countof(DAT_ARRAY_00ec0840::instance); ++row) {
                    // The row's start is taken from the buffer and the row number each time; a pointer stepped by 800
                    // per row costs the zero register the original keeps in ebp from the function's entry.
                    byte const* const line
                        = (byte const*)DAT_TextureRenderCoreObject::instance.gmAndGfxImageDataBuffer + row * 800;
                    // The bounds are tested after each pass: with them in the for header the count test moves first.
                    int x = 0;
                    int count = 0;
                    for (;;) {
                        // One variable for the pixel under test, read again inside the run; the run's colour is its
                        // copy.
                        byte pixel = line[x];
                        if (pixel != 0 && pixel >= 21 && pixel <= 40) {
                            byte const colour = pixel;
                            int width = 1;
                            int const start = x;
                            for (; x < 800; ++x, ++width) {
                                pixel = line[x];
                                if (pixel == 0) {
                                    break;
                                }
                                if (pixel > 20) {
                                    if (pixel != colour) {
                                        break;
                                    }
                                } else {
                                    DAT_ARRAY_00ed26d0::instance[pixel].y = row;
                                    DAT_ARRAY_00ed26d0::instance[pixel].x = x;
                                }
                            }
                            DAT_ARRAY_00ec0840::instance[row].type[count] = 40 - colour;
                            DAT_ARRAY_00ec0840::instance[row].x[count] = start;
                            DAT_ARRAY_00ec0840::instance[row].width[count] = width;
                            ++count;
                        }
                        ++x;
                        if (x >= 800 || count >= 12) {
                            break;
                        }
                    }
                    DAT_ARRAY_00ec0840::instance[row].count = count;
                }
            }
            MACRO_CALL(OS_Func::_free_base)(info);
            MACRO_CALL(OS_Func::_fclose)(file);
        }

    }
}
}
