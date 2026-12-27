#include "../BitMapState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/IO/Enums/BitmapConstants.hpp"

#include "OpenSHC/Globals/COL_MAGENTA.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace IO {

    using OpenSHC::IO::Enums::BC_FACE_SIZE;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00472450
    // FUNCTION: STRONGHOLDCRUSADER 0x00472230
    void BitMapState::setBMPFacesToMagenta()
    {
        for (int faceIndex = 20; faceIndex < 28; ++faceIndex) {
            DAT_LowLevelMemory.fillMemory_ShortValue(BC_FACE_SIZE, COL_MAGENTA.shortValue,
                ((unsigned char (*)[BC_FACE_SIZE])DAT_TextureRenderCoreObject.bitmapsFaces_0x94)[faceIndex]);
        }
    }

}
}
