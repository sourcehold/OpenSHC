#include "../BitMapState.func.hpp"

#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/OS.func.hpp"

#include "OpenSHC/Globals/DAT_ResourceManager.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00472600
    // FUNCTION: STRONGHOLDCRUSADER 0x004723E0
    void BitMapState::loadAndBlitBitmap(void* surface)
    {
        this->address = (dword)OS::_malloc(this->size);
        if (!this->address) {
            return;
        }

        this->surface = (unsigned short*)surface;
        this->mbr_0x47c = 0;
#ifdef UNICODE
        int _fileDescriptor = OS::_ucrt_open(DAT_ResourceManager.getFileNameOfCurrentActiveResource(), _O_BINARY, 0);
#else
        char* _Filename = DAT_ResourceManager.getFileNameOfCurrentActiveResource();
        int _fileDescriptor = OS::_ucrt_open(_Filename, _O_BINARY, 0);
#endif
        OS::_ucrt_lseek(_fileDescriptor, this->bitmapFileHeader.bfOffBits, FILE_BEGIN);
        OS::_ucrt_read(_fileDescriptor, (void*)this->address, this->size);
        OS::_ucrt_close(_fileDescriptor);
        if (this->biBitCount == 8) {
            this->copyBitmapToTextureBuffer();
        }
        this->step2 = 1;
        this->step = 1;
        if (this->biBitCount == 24) {
            this->blitBitmap24BitToSurface565(0);
        } else if (this->biBitCount == 8) {
            this->blitPalettedBitmapToSurface565(0);
        }
        OS::_free_base((void*)this->address);
        this->address = 0;
        this->surface = 0;
    }

}
}
