#include "../ResourceManager.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/OS.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004721E0
    // FUNCTION: STRONGHOLDCRUSADER 0x00471FC0
    BOOLEnum ResourceManager::readNextPartOfCurrentResourceIntoMemory(
        void* destination, int partSize, char* fileExtension)
    {
        DAT_LowLevelMemory.fillMemory_ByteValue(1000, '\0', this->resourceFileNameArray[0]);
        DAT_LowLevelMemory.putFileNameAndAppendFileExtension(
            this->resourceFileNameArray[this->currentActiveResourceType], this->resourceFileNameArray[0],
            fileExtension);

        FileResourceTypeInt tempActiveResource = this->currentActiveResourceType;
        this->currentActiveResourceType = NULL;

#ifdef UNICODE
        this->fileHandle = OS::_ucrt_open(this->getFileNameOfCurrentActiveResource(), _O_BINARY, 0);
#else
        char* _Filename = this->getFileNameOfCurrentActiveResource();
        this->fileHandle = OS::_ucrt_open(_Filename, _O_BINARY, 0);
#endif

        this->currentActiveResourceType = tempActiveResource;

        if (this->fileHandle == -1) {
            return FALSE;
        }
        OS::_ucrt_lseek(this->fileHandle, this->loadPositionInCurrentResource, FILE_BEGIN);
        this->loadPositionInCurrentResource += OS::_ucrt_read(this->fileHandle, destination, partSize);
        OS::_ucrt_close(this->fileHandle);
        return TRUE;
    }

} // namespace IO
} // namespace OpenSHC
