#include "../ResourceManager.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/OS.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00472130
    // FUNCTION: STRONGHOLDCRUSADER 0x00471F10
    BOOLEnum ResourceManager::readFirstPartOfCurrentResourceIntoMemory(
        void* destination, int partSize, char* fileExtension)
    {
        // Why do these not use the complete size? Or it the array not 1001 bytes? But what about the instructions that
        // basically use this number?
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
        this->loadPositionInCurrentResource = OS::_ucrt_read(this->fileHandle, destination, partSize);
        OS::_ucrt_close(this->fileHandle);
        return TRUE;
    }

} // namespace IO
} // namespace OpenSHC
