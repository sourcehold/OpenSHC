#include "../BitMapState.func.hpp"

#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_ResourceManager.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00478A70
    // FUNCTION: STRONGHOLDCRUSADER 0x004788A0
    void BitMapState::loadFacesBMP()
    {
        DAT_ResourceManager.resolveResourceFileName(FRT_BMP, s_faces_bmp_005a6500);
        this->loadBitmapHeader();

        unsigned char* surface = (unsigned char*)OS::_malloc(this->stride16bit * this->high);
        this->loadAndBlitBitmap(surface);
        int x = 7;
        for (int faceIndex = 0; faceIndex < 10; ++faceIndex) {
            this->readBitmapFace(surface, x, 7, faceIndex);
            this->readBitmapFace(surface, x, 81, faceIndex + 10);
            x += 71;
        }
        OS::_free_base(surface);
    }

}
}
