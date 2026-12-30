#include "../ResourceManager.func.hpp"

#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_TextInputDefinedData.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046C6A0
    // FUNCTION: STRONGHOLDCRUSADER 0x0046C480
    void ResourceManager::setHelpFileFilter()
    {
        this->openFileNameA.lpstrFilter = DAT_TextInputDefinedData.hlpFileExtension;
        this->openFileNameA.nFilterIndex = 1;
        this->openFileNameA.lpstrDefExt = DAT_TextInputDefinedData.hlpFileExtension;
        this->openFileNameA.lpstrInitialDir = S_HELP__005A5A24;
    }

} // namespace IO
} // namespace OpenSHC
