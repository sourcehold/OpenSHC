#include "../ResourceManager.func.hpp"

#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_TextInputDefinedData.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046C6D0
    // FUNCTION: STRONGHOLDCRUSADER 0x0046C4B0
    void ResourceManager::setSoundFileFilter()

    {
        this->openFileNameA.lpstrFilter = DAT_TextInputDefinedData.wavFileExtension;
        this->openFileNameA.nFilterIndex = 1;
        this->openFileNameA.lpstrDefExt = DAT_TextInputDefinedData.wavFileExtension;
        this->openFileNameA.lpstrInitialDir = S_FX__005A5A2C;
    }

} // namespace IO
} // namespace OpenSHC
