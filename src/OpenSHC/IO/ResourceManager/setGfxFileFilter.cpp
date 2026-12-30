#include "../ResourceManager.func.hpp"

#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_TextInputDefinedData.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046C670
    // FUNCTION: STRONGHOLDCRUSADER 0x0046C450
    void ResourceManager::setGfxFileFilter()
    {
        this->openFileNameA.lpstrFilter = DAT_TextInputDefinedData.tgxFileExtension;
        this->openFileNameA.nFilterIndex = 1;
        this->openFileNameA.lpstrDefExt = DAT_TextInputDefinedData.tgxFileExtension;
        this->openFileNameA.lpstrInitialDir = S_GFX__005A5A1C;
    }

} // namespace IO
} // namespace OpenSHC
