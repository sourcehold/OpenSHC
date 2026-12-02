#include "../TextManager.func.hpp"

#include "OpenSHC/Text/Enums/SlantedFontSet.hpp"

#include "OpenSHC/IO/Graphics/GmID.hpp"

#include "OpenSHC/Globals/DAT_GMImageHeaders.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"

namespace OpenSHC {
namespace Text {

    using OpenSHC::Text::Enums::SFS_LARGE;
    using OpenSHC::Text::Enums::SFS_LARGE_ALT_UNK;
    using OpenSHC::Text::Enums::SFS_SMALL;
    using OpenSHC::Text::Enums::SFS_SMALL_ALT;

    // FUNCTION: STRONGHOLDCRUSADER 0x0046A4D0
    int TextManager::calcRenderedNumberWidth(int number, SlantedFontSetInt fontSet)
    {
        int fullWidth = 0;
        if (number == -1) {
            int pictureOffset;
            if (fontSet == SFS_LARGE) {
                pictureOffset = 10;
            } else if (fontSet == SFS_SMALL) {
                pictureOffset = 21;
            } else if (fontSet == SFS_LARGE_ALT_UNK) {
                pictureOffset = 32;
            } else {
                pictureOffset = 43;
            }
            return DAT_GMImageHeaders::instance
                       .imh[GMFirstPictureIndex::instance[IO::Graphics::GID_FONT_SLANTED] + pictureOffset]
                       .width
                - 2;
        }
        int const divisors[] = { 100000, 10000, 1000, 100, 10 };
        for (int i = 0; i < countof(divisors); ++i) {
            int numberPicOffset = number / divisors[i];
            if (numberPicOffset == 0) {
                continue;
            }
            numberPicOffset %= 10;
            if (fontSet == SFS_SMALL) {
                numberPicOffset += 11;
            } else if (fontSet == SFS_LARGE_ALT_UNK) {
                numberPicOffset += 22;
            } else if (fontSet == SFS_SMALL_ALT) {
                numberPicOffset += 33;
            }
            fullWidth += DAT_GMImageHeaders::instance
                             .imh[GMFirstPictureIndex::instance[IO::Graphics::GID_FONT_SLANTED] + numberPicOffset]
                             .width
                - 2;
        }
        int numberPicOffset = number % 10;
        if (fontSet == SFS_SMALL) {
            numberPicOffset += 11;
        } else if (fontSet == SFS_LARGE_ALT_UNK) {
            numberPicOffset += 22;
        } else if (fontSet == SFS_SMALL_ALT) {
            numberPicOffset += 33;
        }
        return fullWidth
            + DAT_GMImageHeaders::instance
                  .imh[GMFirstPictureIndex::instance[IO::Graphics::GID_FONT_SLANTED] + numberPicOffset]
                  .width
            - 2;
    }

}
}
