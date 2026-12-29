#include "../FilePackager.func.hpp"

#include "OpenSHC/IO/DecoderState.func.hpp"
#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/OS.func.hpp"

#include "OpenSHC/Globals/DAT_DecoderState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004752C0
    // FUNCTION: STRONGHOLDCRUSADER 0x004750E0
    void FilePackager::readMapHeaderSectionByID(MapSectionAddress* mapSectionAddrArray, int sectionID)
    {
        RenderLoadAndSaveBar* _loadAndSaveBarFunc = this->loadAndSaveBarFunc;
        this->loadAndSaveBarFunc = NULL;

        this->tempMem = OS::_malloc(OPENSHC_FILE_BUFFER_SIZE);
        if (!this->tempMem) {
            return;
        }

#ifdef UNICODE
        int _fileDescriptor = OS::_ucrt_open(DAT_ResourceManager.getFileNameOfCurrentActiveResource(), _O_BINARY, 0);
#else
        char* _Filename = DAT_ResourceManager.getFileNameOfCurrentActiveResource();

        int _fileDescriptor = OS::_ucrt_open(_Filename, _O_BINARY, 0);
#endif
        if (_fileDescriptor == -1) {
            OS::_free_base(this->tempMem);
            this->tempMem = NULL;
            return;
        }

        OS::_ucrt_read(_fileDescriptor, &this->directorySize, sizeof(this->directorySize));
        if (this->directorySize < 0) {
            int _size;

            OS::_ucrt_read(_fileDescriptor, &_size, sizeof(_size));
            while (_size) {
                OS::_ucrt_lseek(_fileDescriptor, _size, FILE_CURRENT);
                OS::_ucrt_read(_fileDescriptor, &_size, sizeof(_size));
            }
            OS::_ucrt_read(_fileDescriptor, &this->directorySize, sizeof(this->directorySize));
        }

        if (this->directorySize == sizeof(this->directorySize) + sizeof(this->oldDirectory)) {
            OS::_ucrt_read(_fileDescriptor, &this->oldDirectory, sizeof(this->oldDirectory));
            this->copyFromOldToNewMapDirectory();
        } else {
            OS::_ucrt_read(_fileDescriptor, &this->directory, this->directorySize - sizeof(this->directorySize));
        }

        OS::_ucrt_read(_fileDescriptor, this->tempMem, this->directory.filePayloadSize);
        OS::_ucrt_close(_fileDescriptor);
        this->loadedFileVersion = this->directory.magicNumOfFileType;

        if (_loadAndSaveBarFunc) {
            (*_loadAndSaveBarFunc)(50);
        }

        this->currentlyReadFileSectionIndex = 0;
        this->directory.filePayloadSize = 0;

        MapSectionAddress* _sectionAddressListStart = mapSectionAddrArray;
        while (this->currentlyReadFileSectionIndex < this->directory.sectionCount) {
            mapSectionAddrArray = _sectionAddressListStart;

            while (this->currentlyReadFileSectionIndex < 150) {
                this->currentlyReadFileSectionMemory = mapSectionAddrArray->address;
                this->currentlyReadFileSectionSize = mapSectionAddrArray->size;
                if (this->currentlyReadFileSectionMemory <= NULL
                    || this->directory.id[this->currentlyReadFileSectionIndex] == mapSectionAddrArray->sectionId) {
                    break;
                }
                ++mapSectionAddrArray;
            }

            if (this->currentlyReadFileSectionMemory > NULL && mapSectionAddrArray->sectionId == sectionID
                && !mapSectionAddrArray->isSkipped) {
                if (!this->directory.isCompressed[this->currentlyReadFileSectionIndex] || this->isCompressionDisabled) {
                    DAT_LowLevelMemory.copyData(this->directory.uncompressedSize[this->currentlyReadFileSectionIndex],
                        (void*)((int)this->tempMem + this->directory.offset[this->currentlyReadFileSectionIndex]),
                        this->currentlyReadFileSectionMemory);
                } else {
                    DAT_DecoderState.decodeData(
                        (void*)((int)this->tempMem + this->directory.offset[this->currentlyReadFileSectionIndex]),
                        this->currentlyReadFileSectionMemory);
                }
            }
            ++this->currentlyReadFileSectionIndex;
        }

        OS::_free_base(this->tempMem);
        this->tempMem = NULL;
    }

} // namespace IO
} // namespace OpenSHC
