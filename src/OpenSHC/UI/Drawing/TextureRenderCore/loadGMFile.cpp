#include "../TextureRenderCore.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/IO/FileResourceType.hpp"
#include "OpenSHC/IO/Graphics/GmImageType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_GMImageHeaders.hpp"
#include "OpenSHC/Globals/DAT_GMImageOffsets.hpp"
#include "OpenSHC/Globals/DAT_GMImageSizes.hpp"
#include "OpenSHC/Globals/DAT_LoadingBarProgress.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_PictureNumToGmIDArray_UNUSED.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00455BE0
        // FUNCTION: STRONGHOLDCRUSADER 0x004559B0
        void TextureRenderCore::loadGMFile(GmID gmID, char* gmFileName)
        {
            // keep the window responsive while the files load
            MSG message;
            if (PeekMessageA(&message, NULL, 0, 0, 0) && GetMessageA(&message, NULL, 0, 0)) {
                TranslateMessage(&message);
                DispatchMessageA(&message);
            }
            BOOLEnum const flag = this->unknownSfxAndGmRelatedFlag;
            int totalSize = 0;
            DAT_LowLevelMemory.fillMemory_ByteValue(
                sizeof(this->gmFileHeaderColorpaletteArray[gmID]), 0, &this->gmFileHeaderColorpaletteArray[gmID]);
            DAT_LowLevelMemory.fillMemory_ByteValue(1000, 0, this->gmFileNameArray_UNUSEDUnk_0x13179c[gmID]);
            DAT_LowLevelMemory.copyData(strlen(gmFileName), gmFileName, this->gmFileNameArray_UNUSEDUnk_0x13179c[gmID]);
            DAT_ResourceManager.resolveResourceFileName(
                OpenSHC::IO::FRT_GM, this->gmFileNameArray_UNUSEDUnk_0x13179c[gmID]);

            // "gm1" names each read: the file's header
            DAT_ResourceManager.readFirstPartOfCurrentResourceIntoMemory(&this->gmFileHeaderColorpaletteArray[gmID],
                sizeof(this->gmFileHeaderColorpaletteArray[gmID]), (char*)s_gm1_005a5068);
            // "gm1": its pictures' offsets
            DAT_ResourceManager.readNextPartOfCurrentResourceIntoMemory(
                &DAT_GMImageOffsets[this->gmNumberOfProcessedPictures],
                this->gmFileHeaderColorpaletteArray[gmID].numberOfPicturesInFile * 4, (char*)s_gm1_005a5068);
            // "gm1": their sizes
            DAT_ResourceManager.readNextPartOfCurrentResourceIntoMemory(
                &DAT_GMImageSizes[this->gmNumberOfProcessedPictures],
                this->gmFileHeaderColorpaletteArray[gmID].numberOfPicturesInFile * 4, (char*)s_gm1_005a5068);
            // "gm1": their headers
            DAT_ResourceManager.readNextPartOfCurrentResourceIntoMemory(
                &DAT_GMImageHeaders.imh[this->gmNumberOfProcessedPictures],
                this->gmFileHeaderColorpaletteArray[gmID].numberOfPicturesInFile * 16, (char*)s_gm1_005a5068);
            // "gm1": their data
            DAT_ResourceManager.readNextPartOfCurrentResourceIntoMemory(this->gmAndGfxImageDataBuffer,
                this->gmFileHeaderColorpaletteArray[gmID].dataSize, (char*)s_gm1_005a5068);
            if (this->gmFileHeaderColorpaletteArray[gmID].ImageType == OpenSHC::IO::Graphics::GIT_Animation) {
                this->transformGmColorTableFromRGB555To565IfRequired(gmID);
            }

            // copy each picture's data behind the ones processed so far; a picture that shares another one's data
            // points at it instead
            int offset = DAT_GMImageOffsets[this->gmNumberOfProcessedPictures];
            for (int picture = this->gmNumberOfProcessedPictures; picture
                < this->gmFileHeaderColorpaletteArray[gmID].numberOfPicturesInFile + this->gmNumberOfProcessedPictures;
                ++picture) {
                DAT_PictureNumToGmIDArray_UNUSED[picture] = gmID;
                // a picture shares when its colour byte is set (flag set) or has bit 2 (flag clear); each arm has
                // the copying of its own (written once, the match is lost)
                if (flag) {
                    byte const colour = DAT_GMImageHeaders.imh[picture].animatedColor;
                    if (colour != 0) {
                        if ((colour & 4) != 0) {
                            DAT_GMImageOffsets[picture] = DAT_GMImageOffsets[picture - 1];
                        } else {
                            DAT_GMImageOffsets[picture]
                                = DAT_GMImageOffsets[DAT_GMImageHeaders.imh[picture].sharedImageRelativeIndex
                                    + picture];
                        }
                        DAT_GMImageSizes[picture]
                            = DAT_GMImageSizes[DAT_GMImageHeaders.imh[picture].sharedImageRelativeIndex + picture];
                    } else {
                        DAT_LowLevelMemory.copyData(DAT_GMImageSizes[picture],
                            this->gmAndGfxImageDataBuffer + DAT_GMImageOffsets[picture],
                            this->gmProcessedImageData + this->gmSizeOfProcessedPictures_0x44 + offset);
                        DAT_GMImageOffsets[picture] = this->gmSizeOfProcessedPictures_0x44 + offset;
                        totalSize += DAT_GMImageSizes[picture];
                        offset += DAT_GMImageSizes[picture];
                        this->adaptGmColorsToRGB565IfRequired(gmID, picture);
                    }
                } else {
                    if ((DAT_GMImageHeaders.imh[picture].animatedColor & 4) != 0) {
                        DAT_GMImageOffsets[picture] = DAT_GMImageOffsets[picture - 1];
                        DAT_GMImageSizes[picture]
                            = DAT_GMImageSizes[DAT_GMImageHeaders.imh[picture].sharedImageRelativeIndex + picture];
                    } else {
                        DAT_LowLevelMemory.copyData(DAT_GMImageSizes[picture],
                            this->gmAndGfxImageDataBuffer + DAT_GMImageOffsets[picture],
                            this->gmProcessedImageData + this->gmSizeOfProcessedPictures_0x44 + offset);
                        DAT_GMImageOffsets[picture] = this->gmSizeOfProcessedPictures_0x44 + offset;
                        totalSize += DAT_GMImageSizes[picture];
                        offset += DAT_GMImageSizes[picture];
                        this->adaptGmColorsToRGB565IfRequired(gmID, picture);
                    }
                }
            }
            this->gmSizeOfProcessedPictures_0x44 += totalSize;
            this->drawLoadingProgressBar(gmID, DAT_LoadingBarProgress + 180);
        }

    }
}
}
